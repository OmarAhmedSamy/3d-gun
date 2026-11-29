// ============================================================================
//  Shader.h - a GPU program (vertex shader + fragment shader).
//
//  The class hides the OpenGL id. Outside code only calls use() and the
//  set...() functions to send values to the shader.
// ============================================================================
#pragma once
#include "Math.h"

class Shader
{
public:
    Shader(const char* vertexSource, const char* fragmentSource);
    ~Shader();

    // A shader owns a GPU object, so copying it is not allowed.
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;
    void setMat4(const char* name, const Mat4& value) const;
    void setVec3(const char* name, const Vec3& value) const;

private:
    static unsigned int compile(unsigned int type, const char* source);

    unsigned int programId;
};
