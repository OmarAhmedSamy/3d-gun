// ============================================================================
//  Application.h - opens the window, reads the keyboard and runs the loop.
//
//  Controls:
//    Left / Right arrows : turn the pistol left and right
//    Up / Down arrows    : tilt the pistol up and down
//    Hold M              : press the magazine release (the magazine drops out)
// ============================================================================
#pragma once
#include <memory>

struct GLFWwindow;
class Shader;
class Pistol;

class Application
{
public:
    Application(int width, int height, const char* title);
    ~Application();

    // Runs until the window is closed. Returns 0 on success.
    int run();

private:
    bool init();
    void handleInput(float deltaTime);
    void render() const;

    int width;
    int height;
    const char* title;

    GLFWwindow* window = nullptr;
    std::unique_ptr<Shader> shader;
    std::unique_ptr<Pistol> pistol;

    static constexpr float ROTATE_SPEED = 90.0f; // degrees per second
};
