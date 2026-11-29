// ============================================================================
//  Mesh.cpp
// ============================================================================
#include "Mesh.h"
#include "Math.h"
#include <glad/glad.h>
#include <cmath>

// ----------------------------------------------------------------------------
//  Mesh (base class)
// ----------------------------------------------------------------------------

Mesh::~Mesh()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
}

void Mesh::upload(const std::vector<float>& vertices)
{
    vertexCount = (int)vertices.size() / 6;

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Attribute 0: position, the first 3 floats of each corner
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Attribute 1: normal, the next 3 floats of each corner
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void Mesh::draw() const
{
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}

// ----------------------------------------------------------------------------
//  CubeMesh
// ----------------------------------------------------------------------------

CubeMesh::CubeMesh()
{
    std::vector<float> vertices =
    {
        // position             // normal
        // Back face (facing -Z)
        -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,

        // Front face (facing +Z)
        -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,

        // Left face (facing -X)
        -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,

        // Right face (facing +X)
         0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f,

        // Bottom face (facing -Y)
        -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,
         0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,

        // Top face (facing +Y)
        -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,
    };

    upload(vertices);
}

// ----------------------------------------------------------------------------
//  CylinderMesh
// ----------------------------------------------------------------------------

// Adds one corner (position + normal) to the list.
static void addVertex(std::vector<float>& list, float x, float y, float z, float nx, float ny, float nz)
{
    list.push_back(x);
    list.push_back(y);
    list.push_back(z);
    list.push_back(nx);
    list.push_back(ny);
    list.push_back(nz);
}

CylinderMesh::CylinderMesh(int slices)
{
    std::vector<float> vertices;

    for (int i = 0; i < slices; i++)
    {
        // The two angles at the edges of this slice
        float angle0 = 2.0f * Math::PI * i / slices;
        float angle1 = 2.0f * Math::PI * (i + 1) / slices;

        // Points around the circle (y and z), and their outward directions
        float c0 = std::cos(angle0), s0 = std::sin(angle0);
        float c1 = std::cos(angle1), s1 = std::sin(angle1);
        float y0 = 0.5f * c0, z0 = 0.5f * s0;
        float y1 = 0.5f * c1, z1 = 0.5f * s1;

        // Round side: a thin rectangle made of 2 triangles.
        // The normal points straight out from the center, which makes it look smooth.
        addVertex(vertices, -0.5f, y0, z0, 0.0f, c0, s0);
        addVertex(vertices,  0.5f, y0, z0, 0.0f, c0, s0);
        addVertex(vertices,  0.5f, y1, z1, 0.0f, c1, s1);
        addVertex(vertices,  0.5f, y1, z1, 0.0f, c1, s1);
        addVertex(vertices, -0.5f, y1, z1, 0.0f, c1, s1);
        addVertex(vertices, -0.5f, y0, z0, 0.0f, c0, s0);

        // Front cap (+X): a triangle from the center to the edge
        addVertex(vertices, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        addVertex(vertices, 0.5f, y0, z0,     1.0f, 0.0f, 0.0f);
        addVertex(vertices, 0.5f, y1, z1,     1.0f, 0.0f, 0.0f);

        // Back cap (-X)
        addVertex(vertices, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f);
        addVertex(vertices, -0.5f, y1, z1,     -1.0f, 0.0f, 0.0f);
        addVertex(vertices, -0.5f, y0, z0,     -1.0f, 0.0f, 0.0f);
    }

    upload(vertices);
}
