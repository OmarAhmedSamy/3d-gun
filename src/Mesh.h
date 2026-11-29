// ============================================================================
//  Mesh.h - a shape stored on the GPU (a cube, a cylinder...).
//
//  Mesh is the base class: it knows how to upload corners to the GPU and
//  draw them. Each kind of shape is a class that inherits from Mesh and
//  only builds its own list of corners.
//
//  Every corner is 6 floats: position (x, y, z) then normal (nx, ny, nz).
//  All shapes fit in a 1 x 1 x 1 box centered on (0, 0, 0), so parts can
//  stretch any shape to the size they want.
// ============================================================================
#pragma once
#include <vector>

class Mesh
{
public:
    virtual ~Mesh();

    // A mesh owns GPU objects, so copying it is not allowed.
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;

protected:
    Mesh() = default;

    // Called by the shape classes once they have built their corners.
    void upload(const std::vector<float>& vertices);

private:
    unsigned int vao = 0;    // remembers how the data is laid out
    unsigned int vbo = 0;    // holds the corner data
    int vertexCount = 0;
};

// A cube: 6 faces, 2 triangles each.
class CubeMesh : public Mesh
{
public:
    CubeMesh();
};

// A cylinder lying along the X axis, built from thin "pie slices".
class CylinderMesh : public Mesh
{
public:
    explicit CylinderMesh(int slices = 24);
};
