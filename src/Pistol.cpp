// ============================================================================
//  Pistol.cpp - where every part of the pistol is placed.
//
//  Each part: position (center), size (length, height, width),
//  tilt around Z in degrees, and color.
// ============================================================================
#include "Pistol.h"
#include "Shader.h"
#include <memory>

// Colors used on the pistol
namespace Colors
{
    const Vec3 Steel     = { 0.35f, 0.36f, 0.38f };
    const Vec3 DarkSteel = { 0.18f, 0.18f, 0.20f };
    const Vec3 Bright    = { 0.60f, 0.60f, 0.62f };
    const Vec3 Black     = { 0.05f, 0.05f, 0.05f };
    const Vec3 Wood      = { 0.45f, 0.25f, 0.12f };
}

// The grip on a 1911 leans back by about 18 degrees.
const float GRIP_TILT = -18.0f;

Pistol::Pistol()
{
    buildSlide();
    buildFrame();
    buildGrip();
    buildTrigger();
    buildControls();
}

// ----------------------------------------------------------------------------
//  Shortcuts
// ----------------------------------------------------------------------------

void Pistol::addBox(Vec3 position, Vec3 size, float tiltDegrees, Vec3 color)
{
    parts.add(std::make_unique<SolidPart>(cube, position, size, tiltDegrees, color));
}

void Pistol::addCylinder(Vec3 position, Vec3 size, Vec3 color)
{
    parts.add(std::make_unique<SolidPart>(cylinder, position, size, 0.0f, color));
}

// ----------------------------------------------------------------------------
//  Slide: the long top block, with the barrel end and the sights
// ----------------------------------------------------------------------------

void Pistol::buildSlide()
{
    // Slide body
    addBox({ 0.10f, 0.35f, 0.0f }, { 2.20f, 0.32f, 0.26f }, 0.0f, Colors::Steel);

    // Barrel bushing (round collar), muzzle, and the dark bore hole
    addCylinder({ 1.200f, 0.36f, 0.0f }, { 0.03f, 0.17f, 0.17f }, Colors::Bright);
    addCylinder({ 1.220f, 0.36f, 0.0f }, { 0.04f, 0.09f, 0.09f }, Colors::DarkSteel);
    addCylinder({ 1.241f, 0.36f, 0.0f }, { 0.01f, 0.05f, 0.05f }, Colors::Black);

    // Recoil spring plug: the small cap under the barrel
    addBox({ 1.205f, 0.23f, 0.0f }, { 0.03f, 0.07f, 0.07f }, 0.0f, Colors::DarkSteel);

    // Front sight: a small blade
    addBox({ 1.10f, 0.53f, 0.0f }, { 0.05f, 0.05f, 0.04f }, 0.0f, Colors::DarkSteel);

    // Rear sight: two posts with a notch between them to aim through
    addBox({ -0.90f, 0.54f, -0.055f }, { 0.06f, 0.06f, 0.07f }, 0.0f, Colors::DarkSteel);
    addBox({ -0.90f, 0.54f,  0.055f }, { 0.06f, 0.06f, 0.07f }, 0.0f, Colors::DarkSteel);

    // Ejection port (right side): where empty shells fly out
    addBox({ 0.25f, 0.40f, 0.128f }, { 0.40f, 0.12f, 0.01f }, 0.0f, Colors::Black);

    // Serrations: thin grooves at the back, a bit wider so they show on both sides
    for (int i = 0; i < 6; i++)
    {
        addBox({ -0.85f + i * 0.06f, 0.35f, 0.0f }, { 0.02f, 0.26f, 0.27f }, 0.0f, Colors::Black);
    }
}

// ----------------------------------------------------------------------------
//  Frame: the lower body, trigger guard, hammer and grip safety
// ----------------------------------------------------------------------------

void Pistol::buildFrame()
{
    // Frame body under the slide
    addBox({ 0.00f, 0.14f, 0.0f }, { 2.00f, 0.12f, 0.22f }, 0.0f, Colors::DarkSteel);

    // Trigger guard: bottom bar and front post
    addBox({ -0.27f, -0.12f, 0.0f }, { 0.55f, 0.05f, 0.12f }, 0.0f, Colors::DarkSteel);
    addBox({  0.00f, -0.03f, 0.0f }, { 0.05f, 0.22f, 0.12f }, 0.0f, Colors::DarkSteel);

    // Hammer, tilted back, with a spur on top
    addBox({ -1.03f, 0.44f, 0.0f }, { 0.08f, 0.14f, 0.08f }, 20.0f, Colors::Black);
    addBox({ -1.08f, 0.51f, 0.0f }, { 0.07f, 0.04f, 0.08f }, 35.0f, Colors::Black);

    // Grip safety (beavertail): protects your hand from the slide
    addBox({ -1.05f, 0.17f, 0.0f }, { 0.14f, 0.06f, 0.20f }, 0.0f, Colors::DarkSteel);
}

// ----------------------------------------------------------------------------
//  Grip: the slanted handle, wooden panels, screws and the magazine
// ----------------------------------------------------------------------------

void Pistol::buildGrip()
{
    // Grip body
    addBox({ -0.82f, -0.30f, 0.0f }, { 0.42f, 0.95f, 0.24f }, GRIP_TILT, Colors::DarkSteel);

    // Wooden panels, a bit wider than the grip so they show on both sides
    addBox({ -0.82f, -0.30f, 0.0f }, { 0.30f, 0.70f, 0.28f }, GRIP_TILT, Colors::Wood);

    // Grip screws: two on each side
    addBox({ -0.743f, -0.062f, -0.145f }, { 0.05f, 0.05f, 0.01f }, 0.0f, Colors::Bright);
    addBox({ -0.897f, -0.538f, -0.145f }, { 0.05f, 0.05f, 0.01f }, 0.0f, Colors::Bright);
    addBox({ -0.743f, -0.062f,  0.145f }, { 0.05f, 0.05f, 0.01f }, 0.0f, Colors::Bright);
    addBox({ -0.897f, -0.538f,  0.145f }, { 0.05f, 0.05f, 0.01f }, 0.0f, Colors::Bright);

    // Mainspring housing: the strip down the back of the grip
    addBox({ -1.00f, -0.24f, 0.0f }, { 0.06f, 0.85f, 0.22f }, GRIP_TILT, Colors::Bright);

    // Magazine: its own class, because it can slide out
    std::unique_ptr<Magazine> newMagazine = std::make_unique<Magazine>(cube, GRIP_TILT);
    magazine = newMagazine.get();
    parts.add(std::move(newMagazine));
}

// ----------------------------------------------------------------------------
//  Trigger: a curved row of small pieces
//
//  The curve's center is in FRONT of the trigger, so the front face (where
//  your finger pulls) is hollow and the trigger bows toward the back.
//  The top piece reaches up into the frame, so there is no gap.
// ----------------------------------------------------------------------------

void Pistol::buildTrigger()
{
    Vec3 arcCenter = { -0.03f, 0.02f, 0.0f };
    float radius = 0.22f;

    // Angles around the center: 158 degrees is the top, 202 is the tip.
    parts.add(std::make_unique<CurvedPart>(cube, arcCenter, radius,
                                           158.0f, 202.0f, 7,
                                           Vec3{ 0.035f, 0.035f, 0.06f },
                                           Colors::Steel));
}

// ----------------------------------------------------------------------------
//  Controls: thumb safety, slide stop and magazine release
// ----------------------------------------------------------------------------

void Pistol::buildControls()
{
    // Thumb safety (left side): a lever with a pad for your thumb
    addBox({ -0.80f, 0.18f, -0.125f }, { 0.20f, 0.05f, 0.03f }, 0.0f, Colors::Black);
    addBox({ -0.70f, 0.21f, -0.140f }, { 0.08f, 0.03f, 0.05f }, 0.0f, Colors::Black);

    // Slide stop (left side): the long lever above the trigger
    addBox({ -0.15f, 0.17f, -0.125f }, { 0.30f, 0.05f, 0.03f }, 0.0f, Colors::Black);

    // Slide stop pin end (right side): pokes through the frame
    addBox({ 0.00f, 0.17f, 0.115f }, { 0.04f, 0.04f, 0.02f }, 0.0f, Colors::Bright);

    // Magazine release button (left side): behind the trigger guard
    addBox({ -0.45f, 0.11f, -0.120f }, { 0.07f, 0.07f, 0.03f }, 0.0f, Colors::Black);
}

// ----------------------------------------------------------------------------
//  Moving and drawing
// ----------------------------------------------------------------------------

void Pistol::turn(float degrees)
{
    turnAngle += degrees;
}

void Pistol::tilt(float degrees)
{
    tiltAngle += degrees;
}

void Pistol::update(bool magazineReleasePressed, float deltaTime)
{
    magazine->update(magazineReleasePressed, deltaTime);
}

void Pistol::draw(const Shader& shader) const
{
    // Turn and tilt the whole pistol, then draw every part with that.
    Mat4 orientation = Math::rotateX(Math::radians(tiltAngle))
                     * Math::rotateY(Math::radians(turnAngle));
    parts.draw(shader, orientation);
}
