// ============================================================================
//  Application.cpp
// ============================================================================
#include "Application.h"
#include "Pistol.h"
#include "Shader.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

// ----------------------------------------------------------------------------
//  Shaders (small programs that run on the GPU)
// ----------------------------------------------------------------------------

// Runs once for each corner: moves it into place on screen and passes its
// normal along (the direction the surface faces, used for lighting).
static const char* VERTEX_SHADER =
"#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 aNormal;\n"
"uniform mat4 uModel;\n"       // places one part in the world
"uniform mat4 uView;\n"        // where the camera is
"uniform mat4 uProjection;\n"  // adds perspective
"out vec3 normal;\n"
"void main()\n"
"{\n"
"    gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);\n"
"    normal = mat3(uModel) * aNormal;\n"
"}\n";

// Runs once for each pixel: surfaces facing the light are brighter.
static const char* FRAGMENT_SHADER =
"#version 330 core\n"
"in vec3 normal;\n"
"uniform vec3 uColor;\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"    vec3 lightDirection = normalize(vec3(0.4, 1.0, 0.8));\n"
"    float diffuse = max(dot(normalize(normal), lightDirection), 0.0);\n"
"    float ambient = 0.3;\n"
"    FragColor = vec4(uColor * (ambient + diffuse * 0.7), 1.0);\n"
"}\n";

// ----------------------------------------------------------------------------

Application::Application(int width, int height, const char* title)
    : width(width), height(height), title(title)
{
}

Application::~Application()
{
    // GPU objects must be freed while the window still exists.
    pistol.reset();
    shader.reset();

    if (window)
    {
        glfwDestroyWindow(window);
    }
    glfwTerminate();
}

// ----------------------------------------------------------------------------
//  Setup: window, OpenGL, shader, camera and the pistol
// ----------------------------------------------------------------------------

bool Application::init()
{
    if (!glfwInit())
    {
        std::cout << "GLFW initialization failed\n";
        return false;
    }

    // Ask for OpenGL 3.3 (core profile, the modern part of OpenGL)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window)
    {
        std::cout << "Window creation failed\n";
        return false;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // limit to the monitor's refresh rate

    // Load the OpenGL functions
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "GLAD initialization failed\n";
        return false;
    }

    // Near surfaces hide the ones behind them
    glEnable(GL_DEPTH_TEST);

    shader = std::make_unique<Shader>(VERTEX_SHADER, FRAGMENT_SHADER);
    pistol = std::make_unique<Pistol>();

    // The camera never moves, so it is set once:
    // pulled back 4 units, with a 45 degree field of view.
    shader->use();
    shader->setMat4("uView", Math::translate({ 0.0f, 0.0f, -4.0f }));
    shader->setMat4("uProjection", Math::perspective(Math::radians(45.0f),
                                                     (float)width / (float)height,
                                                     0.1f, 100.0f));
    return true;
}

// ----------------------------------------------------------------------------
//  Main loop
// ----------------------------------------------------------------------------

int Application::run()
{
    if (!init())
    {
        return -1;
    }

    float lastTime = (float)glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        // Time since the last frame, so speed is the same on any PC
        float currentTime = (float)glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        handleInput(deltaTime);
        render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}

void Application::handleInput(float deltaTime)
{
    float step = ROTATE_SPEED * deltaTime;

    // Arrow keys turn and tilt the pistol
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  pistol->turn(-step);
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) pistol->turn(step);
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    pistol->tilt(-step);
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  pistol->tilt(step);

    // Holding M presses the magazine release
    bool magazineRelease = glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS;
    pistol->update(magazineRelease, deltaTime);
}

void Application::render() const
{
    // Light gray background, and clear the depth information
    glClearColor(0.8f, 0.8f, 0.8f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader->use();
    pistol->draw(*shader);
}
