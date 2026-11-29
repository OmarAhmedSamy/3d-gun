// ============================================================================
//  Part.h - the pieces a model is made of.
//
//  Part is the base class. Every kind of part knows how to draw itself, so
//  the pistol can keep a list of Parts and call draw() on each one without
//  caring what kind it is (this is polymorphism).
//
//    Part
//     |- SolidPart   one shape (box or cylinder), stretched and placed
//     |- CurvedPart  a row of small boxes that follow a curve (the trigger)
//     |- PartGroup   a list of parts that move together
//          |- Magazine  a group that slides out of the grip
// ============================================================================
#pragma once
#include "Math.h"
#include <memory>
#include <vector>

class Mesh;
class Shader;

// ----------------------------------------------------------------------------
class Part
{
public:
    virtual ~Part() = default;

    // Draws the part. "parent" is the transform of whatever this part is
    // attached to (for example, the whole pistol after it is turned).
    virtual void draw(const Shader& shader, const Mat4& parent) const = 0;
};

// ----------------------------------------------------------------------------
class SolidPart : public Part
{
public:
    // The shape is stretched to "size", tilted around Z, then moved to "position".
    SolidPart(const Mesh& mesh, Vec3 position, Vec3 size, float tiltDegrees, Vec3 color);

    void draw(const Shader& shader, const Mat4& parent) const override;

private:
    const Mesh& mesh;
    Vec3 position;
    Vec3 size;
    float tiltDegrees;
    Vec3 color;
};

// ----------------------------------------------------------------------------
class CurvedPart : public Part
{
public:
    // Places "pieces" small boxes along part of a circle, from startDegrees
    // to endDegrees, each one turned to follow the curve.
    CurvedPart(const Mesh& mesh, Vec3 arcCenter, float radius,
               float startDegrees, float endDegrees, int pieces,
               Vec3 pieceSize, Vec3 color);

    void draw(const Shader& shader, const Mat4& parent) const override;

private:
    std::vector<SolidPart> segments;
};

// ----------------------------------------------------------------------------
class PartGroup : public Part
{
public:
    void add(std::unique_ptr<Part> part);

    // Draws every part in the group, all shifted by the group's offset.
    void draw(const Shader& shader, const Mat4& parent) const override;

protected:
    // Only groups (and classes built on them) may move the whole group.
    void setOffset(Vec3 newOffset);

private:
    std::vector<std::unique_ptr<Part>> parts;
    Vec3 offset = { 0.0f, 0.0f, 0.0f };
};

// ----------------------------------------------------------------------------
class Magazine : public PartGroup
{
public:
    // The magazine slides along the grip, which leans by gripTiltDegrees.
    Magazine(const Mesh& cube, float gripTiltDegrees);

    // Slides out while the release is pressed, and back in when it is let go.
    void update(bool releasePressed, float deltaTime);

private:
    float gripTiltDegrees;
    float drop = 0.0f; // how far out it is (0 = fully inside)

    static constexpr float MAX_DROP = 0.6f;
    static constexpr float SPEED = 2.0f; // units per second
};
