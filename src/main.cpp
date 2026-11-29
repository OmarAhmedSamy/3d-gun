// ============================================================================
//  A simple 3D pistol inspired by the 1911.
//
//  How the code is organized:
//    Math        - Vec3, Mat4 and the matrix functions (no math library)
//    Shader      - the GPU program that colors and lights the shapes
//    Mesh        - shapes on the GPU: CubeMesh and CylinderMesh
//    Part        - pieces of a model: SolidPart, CurvedPart, PartGroup, Magazine
//    Pistol      - places every part of the pistol
//    Application - the window, keyboard and main loop
// ============================================================================
#include "Application.h"

int main()
{
    Application app(800, 600, "3D Pistol");
    return app.run();
}
