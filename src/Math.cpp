// ============================================================================
//  Math.cpp - how each matrix is built.
// ============================================================================
#include "Math.h"
#include <cmath>

Mat4 operator*(const Mat4& a, const Mat4& b)
{
    Mat4 result = {};
    for (int col = 0; col < 4; col++)
    {
        for (int row = 0; row < 4; row++)
        {
            float sum = 0.0f;
            for (int k = 0; k < 4; k++)
            {
                sum += a.m[k * 4 + row] * b.m[col * 4 + k];
            }
            result.m[col * 4 + row] = sum;
        }
    }
    return result;
}

namespace Math
{
    float radians(float degrees)
    {
        return degrees * PI / 180.0f;
    }

    Mat4 identity()
    {
        Mat4 result = {};
        result.m[0] = 1.0f;
        result.m[5] = 1.0f;
        result.m[10] = 1.0f;
        result.m[15] = 1.0f;
        return result;
    }

    Mat4 translate(const Vec3& offset)
    {
        Mat4 result = identity();
        result.m[12] = offset.x;
        result.m[13] = offset.y;
        result.m[14] = offset.z;
        return result;
    }

    Mat4 scale(const Vec3& factors)
    {
        Mat4 result = identity();
        result.m[0] = factors.x;
        result.m[5] = factors.y;
        result.m[10] = factors.z;
        return result;
    }

    Mat4 rotateX(float angleRadians)
    {
        float c = std::cos(angleRadians);
        float s = std::sin(angleRadians);
        Mat4 result = identity();
        result.m[5] = c;   result.m[9] = -s;
        result.m[6] = s;   result.m[10] = c;
        return result;
    }

    Mat4 rotateY(float angleRadians)
    {
        float c = std::cos(angleRadians);
        float s = std::sin(angleRadians);
        Mat4 result = identity();
        result.m[0] = c;   result.m[8] = s;
        result.m[2] = -s;  result.m[10] = c;
        return result;
    }

    Mat4 rotateZ(float angleRadians)
    {
        float c = std::cos(angleRadians);
        float s = std::sin(angleRadians);
        Mat4 result = identity();
        result.m[0] = c;   result.m[4] = -s;
        result.m[1] = s;   result.m[5] = c;
        return result;
    }

    Mat4 perspective(float fovRadians, float aspect, float nearPlane, float farPlane)
    {
        float f = 1.0f / std::tan(fovRadians / 2.0f);
        Mat4 result = {};
        result.m[0] = f / aspect;
        result.m[5] = f;
        result.m[10] = (farPlane + nearPlane) / (nearPlane - farPlane);
        result.m[11] = -1.0f;
        result.m[14] = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);
        return result;
    }
}
