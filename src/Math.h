// ============================================================================
//  Math.h - the small amount of 3D math the program needs.
//
//  Vec3 holds three numbers (a position, a size or a color).
//  Mat4 is a 4x4 matrix that moves, turns, stretches or projects things.
// ============================================================================
#pragma once

struct Vec3
{
    float x, y, z;
};

// 16 floats stored column by column, which is the order OpenGL expects.
// Element (row, col) lives at m[col * 4 + row].
struct Mat4
{
    float m[16];
};

// a * b means "apply b first, then a".
Mat4 operator*(const Mat4& a, const Mat4& b);

namespace Math
{
    const float PI = 3.14159265f;

    float radians(float degrees);

    Mat4 identity();                         // does nothing
    Mat4 translate(const Vec3& offset);      // moves
    Mat4 scale(const Vec3& factors);         // stretches
    Mat4 rotateX(float angleRadians);        // tilts forward / backward
    Mat4 rotateY(float angleRadians);        // turns left / right
    Mat4 rotateZ(float angleRadians);        // tilts like a clock hand

    // Makes far things look smaller, like a real camera.
    Mat4 perspective(float fovRadians, float aspect, float nearPlane, float farPlane);
}
