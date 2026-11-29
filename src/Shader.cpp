// ============================================================================
//  Shader.cpp
// ============================================================================
#include "Shader.h"
#include <glad/glad.h>

Shader::Shader(const char* vertexSource, const char* fragmentSource)
{
    unsigned int vertexShader = compile(GL_VERTEX_SHADER, vertexSource);
    unsigned int fragmentShader = compile(GL_FRAGMENT_SHADER, fragmentSource);

    // Link both shaders into one program
    programId = glCreateProgram();
    glAttachShader(programId, vertexShader);
    glAttachShader(programId, fragmentShader);
    glLinkProgram(programId);

    // The program keeps its own copy, so the separate shaders can go.
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

Shader::~Shader()
{
    glDeleteProgram(programId);
}

unsigned int Shader::compile(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    return shader;
}

void Shader::use() const
{
    glUseProgram(programId);
}

void Shader::setMat4(const char* name, const Mat4& value) const
{
    glUniformMatrix4fv(glGetUniformLocation(programId, name), 1, GL_FALSE, value.m);
}

void Shader::setVec3(const char* name, const Vec3& value) const
{
    glUniform3f(glGetUniformLocation(programId, name), value.x, value.y, value.z);
}
