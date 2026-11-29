// ============================================================================
//  Pistol.h - a 1911-inspired pistol built from simple parts.
//
//  The pistol owns its shapes and parts. Outside code can only turn it,
//  tilt it, press the magazine release, and draw it.
//
//  Directions: +X points out of the barrel, +Y is up, Z is the pistol's width.
//  The pistol's LEFT side is -Z (safety, slide stop, magazine release live
//  there), and its RIGHT side is +Z (ejection port).
// ============================================================================
#pragma once
#include "Mesh.h"
#include "Part.h"

class Shader;

class Pistol
{
public:
    Pistol();

    void turn(float degrees);   // left / right
    void tilt(float degrees);   // up / down

    void update(bool magazineReleasePressed, float deltaTime);
    void draw(const Shader& shader) const;

private:
    // Each function adds one area of the pistol.
    void buildSlide();
    void buildFrame();
    void buildGrip();
    void buildTrigger();
    void buildControls();

    // Shortcuts for adding parts
    void addBox(Vec3 position, Vec3 size, float tiltDegrees, Vec3 color);
    void addCylinder(Vec3 position, Vec3 size, Vec3 color);

    // Shapes shared by all parts (declared first so they exist before the parts)
    CubeMesh cube;
    CylinderMesh cylinder;

    PartGroup parts;
    Magazine* magazine = nullptr; // also stored in "parts"; kept here to move it

    float turnAngle = 180.0f; // start showing the left side
    float tiltAngle = 15.0f;  // slightly from above
};
