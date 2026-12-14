#include <glad/gl.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <iostream>

#include "game.h"
#include "resource_manager.h"


// Update the viewport when the window is resized.
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    (void)window;

    glViewport(0, 0, width, height);
}


// Record which keys are pressed or released.
void key_callback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods
)
{
    (void)scancode;
    (void)mods;

    Game* game = static_cast<Game*>(
        glfwGetWindowUserPointer(window)
    );

    if (game != nullptr && key >= 0 && key < 1024)
    {
        if (action == GLFW_PRESS)
        {
            game->Keys[key] = true;
        }
        else if (action == GLFW_RELEASE)
        {
            game->Keys[key] = false;
        }
    }

    // Escape closes the window.
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}


int main()
{
    // 1. Initialize GLFW.
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW!\n";
        return -1;
    }

    // 2. Request OpenGL 3.3 core.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    // 3. Create the window.
    GLFWwindow* window = glfwCreateWindow(
        800,
        600,
        "Breakout Game",
        nullptr,
        nullptr
    );

    if (window == nullptr)
    {
        std::cerr << "Failed to create the window!\n";

        glfwTerminate();
        return -1;
    }

    // 4. Make the OpenGL context current.
    glfwMakeContextCurrent(window);

    // 5. Initialize GLAD.
    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD!\n";

        glfwDestroyWindow(window);
        glfwTerminate();

        return -1;
    }
    
    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    // Enable vertical synchronization.
    glfwSwapInterval(1);

    // Register the window-resize callback.
    glfwSetFramebufferSizeCallback(
        window,
        framebuffer_size_callback
    );

    // Set the initial viewport using framebuffer dimensions.
    int framebufferWidth;
    int framebufferHeight;

    glfwGetFramebufferSize(
        window,
        &framebufferWidth,
        &framebufferHeight
    );

    glViewport(
        0,
        0,
        framebufferWidth,
        framebufferHeight
    );


    int exitCode = 0;

    {
        // Create the game after the OpenGL context exists.
        Game breakout(800, 600);

        // Make the game accessible to the GLFW callbacks.
        glfwSetWindowUserPointer(window, &breakout);

        glfwSetKeyCallback(
            window,
            key_callback
        );

        // Initialize the game's resources.
        breakout.Init();

        if (!breakout.IsInitialized())
        {
            std::cerr
                << "Failed to initialize the game!\n";

            exitCode = -1;
        }
        else
        {
            // Initialize timing.
            float lastFrame =
                static_cast<float>(glfwGetTime());

            // Main game loop.
            while (!glfwWindowShouldClose(window))
            {
                float currentFrame =
                    static_cast<float>(glfwGetTime());

                float deltaTime = currentFrame - lastFrame;

                lastFrame = currentFrame;

                // Process GLFW events and update key states.
                glfwPollEvents();

                // Run the game.
                breakout.ProcessInput(deltaTime);
                breakout.Update(deltaTime);
                breakout.Render();

                // Display the rendered frame.
                glfwSwapBuffers(window);
            }
        }

        // The Game destructor runs here, while the
        // OpenGL context is still valid.
    }
    // Release all managed OpenGL resources.
    ResourceManager::Clear();
    // Destroy GLFW resources after the Game is destroyed.
    glfwDestroyWindow(window);
    glfwTerminate();

    return exitCode;
}