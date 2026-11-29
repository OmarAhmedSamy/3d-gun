// ============================================================================
//  Part.cpp
// ============================================================================
#include "Part.h"
#include "Mesh.h"
#include "Shader.h"
#include <cmath>

// ----------------------------------------------------------------------------
//  SolidPart
// ----------------------------------------------------------------------------

SolidPart::SolidPart(const Mesh& mesh, Vec3 position, Vec3 size, float tiltDegrees, Vec3 color)
    : mesh(mesh), position(position), size(size), tiltDegrees(tiltDegrees), color(color)
{
}

void SolidPart::draw(const Shader& shader, const Mat4& parent) const
{
    // Read right to left: stretch, then tilt, then move, then follow the parent.
    Mat4 model = parent
               * Math::translate(position)
               * Math::rotateZ(Math::radians(tiltDegrees))
               * Math::scale(size);

    shader.setMat4("uModel", model);
    shader.setVec3("uColor", color);
    mesh.draw();
}

// ----------------------------------------------------------------------------
//  CurvedPart
// ----------------------------------------------------------------------------

CurvedPart::CurvedPart(const Mesh& mesh, Vec3 arcCenter, float radius,
                       float startDegrees, float endDegrees, int pieces,
                       Vec3 pieceSize, Vec3 color)
{
    for (int i = 0; i < pieces; i++)
    {
        // Where along the curve this piece sits (0 = start, 1 = end)
        float t = (float)i / (pieces - 1);
        float angleDegrees = startDegrees + t * (endDegrees - startDegrees);
        float angle = Math::radians(angleDegrees);

        Vec3 position = { arcCenter.x + radius * std::cos(angle),
                          arcCenter.y + radius * std::sin(angle),
                          arcCenter.z };

        // Tilting by the same angle lines the piece up with the curve.
        segments.emplace_back(mesh, position, pieceSize, angleDegrees, color);
    }
}

void CurvedPart::draw(const Shader& shader, const Mat4& parent) const
{
    for (const SolidPart& segment : segments)
    {
        segment.draw(shader, parent);
    }
}

// ----------------------------------------------------------------------------
//  PartGroup
// ----------------------------------------------------------------------------

void PartGroup::add(std::unique_ptr<Part> part)
{
    parts.push_back(std::move(part));
}

void PartGroup::setOffset(Vec3 newOffset)
{
    offset = newOffset;
}

void PartGroup::draw(const Shader& shader, const Mat4& parent) const
{
    Mat4 groupTransform = parent * Math::translate(offset);

    // Each part draws itself in its own way (box, curve, another group...).
    for (const std::unique_ptr<Part>& part : parts)
    {
        part->draw(shader, groupTransform);
    }
}

// ----------------------------------------------------------------------------
//  Magazine
// ----------------------------------------------------------------------------

Magazine::Magazine(const Mesh& cube, float gripTiltDegrees)
    : gripTiltDegrees(gripTiltDegrees)
{
    const Vec3 steel = { 0.35f, 0.36f, 0.38f };
    const Vec3 black = { 0.05f, 0.05f, 0.05f };

    // Body: the box that holds the bullets (hidden inside the grip when loaded)
    add(std::make_unique<SolidPart>(cube, Vec3{ -0.84f, -0.33f, 0.0f },
                                    Vec3{ 0.28f, 0.85f, 0.18f }, gripTiltDegrees, steel));

    // Base plate: the flat plate at the bottom of the grip
    add(std::make_unique<SolidPart>(cube, Vec3{ -0.97f, -0.77f, 0.0f },
                                    Vec3{ 0.36f, 0.05f, 0.20f }, gripTiltDegrees, black));
}

void Magazine::update(bool releasePressed, float deltaTime)
{
    // Slide out or back in, and stay between fully in and fully out.
    drop += (releasePressed ? SPEED : -SPEED) * deltaTime;
    if (drop < 0.0f)     drop = 0.0f;
    if (drop > MAX_DROP) drop = MAX_DROP;

    // The grip leans, so "down the grip" is a little backward too.
    float angle = Math::radians(gripTiltDegrees);
    setOffset({ std::sin(angle) * drop, -std::cos(angle) * drop, 0.0f });
}
