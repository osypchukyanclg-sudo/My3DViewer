#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include "GeometryPrimitives.h"
#include "OpenglRenderSystem.h"
#include "ViewerWindow.h"

void renderScene(OpenglRenderSystem& rs, bool showPyramid)
{
    static const auto cubeData = GeometryPrimitives::createCubeVertices();
    static const auto pyramidData = GeometryPrimitives::createPyramidVertices();
    rs.renderTriangleSoup(showPyramid ? pyramidData : cubeData);
}

void moveObject(OpenglRenderSystem& rs, glm::vec3 offset)
{
    rs.setViewMatrix(glm::translate(rs.getViewMatrix(), offset));
}

void rotateObject(OpenglRenderSystem& rs, float angleDeg, glm::vec3 axis)
{
    rs.setWorldMatrix(glm::rotate(rs.getWorldMatrix(), glm::radians(angleDeg), axis));
}

int main()
{
    try
    {
        constexpr uint32_t width = 800;
        constexpr uint32_t height = 600;

        ViewerWindow window("My3DViewer", width, height);
        OpenglRenderSystem rs;
        bool showPyramid = true;

        window.setKeyCallback([&](KeyCode key, Action action, Modifier mods)
        {
            if (action == Action::Press || action == Action::Repeat)
            {
                if (key == KeyCode::Up)    moveObject(rs, { 0.0f, +0.1f, 0.0f });
                if (key == KeyCode::Down)  moveObject(rs, { 0.0f, -0.1f, 0.0f });
                if (key == KeyCode::Left)  moveObject(rs, { -0.1f, 0.0f, 0.0f });
                if (key == KeyCode::Right) moveObject(rs, { +0.1f, 0.0f, 0.0f });

                if (key == KeyCode::A) rotateObject(rs, -5.0f, { 0.0f, 1.0f, 0.0f });
                if (key == KeyCode::D) rotateObject(rs, +5.0f, { 0.0f, 1.0f, 0.0f });
                if (key == KeyCode::W) rotateObject(rs, -5.0f, { 1.0f, 0.0f, 0.0f });
                if (key == KeyCode::S) rotateObject(rs, +5.0f, { 1.0f, 0.0f, 0.0f });
            }

            if (action == Action::Press)
            {
                if (key == KeyCode::Space)  showPyramid = !showPyramid;
                if (key == KeyCode::Num1)   showPyramid = false;
                if (key == KeyCode::Num2)   showPyramid = true;
                if (key == KeyCode::Escape) glfwSetWindowShouldClose(window.getGLFWHandle(), GLFW_TRUE);
            }
        });

        window.setScrollCallback([&](double xoffset, double yoffset)
        {
            moveObject(rs, { 0.0f, 0.0f, static_cast<float>(yoffset) * 0.2f });
        });

        rs.init();
        rs.setupLight(0, { 2.0f, 4.0f, 3.0f }, { 0.3f, 0.3f, 0.3f }, { 0.8f, 0.8f, 0.8f }, { 0.5f, 0.5f, 0.5f });
        rs.turnLight(0, true);

        glm::mat4 view = glm::lookAt(glm::vec3(1.5f, 1.2f, 2.8f), glm::vec3(0.0f, 0.2f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        rs.setViewMatrix(view);

        while (!glfwWindowShouldClose(window.getGLFWHandle()))
        {
            uint32_t w = window.getWidth();
            uint32_t h = window.getHeight();
            if (w > 0 && h > 0)
            {
                rs.setViewport(0, 0, w, h);
                glm::mat4 proj = glm::perspective(glm::radians(60.0f), static_cast<float>(w) / static_cast<float>(h), 0.1f, 500.0f);
                rs.setProjectionMatrix(proj);
            }

            rs.clearDisplay(0.2f, 0.22f, 0.26f);
            renderScene(rs, showPyramid);

            glfwSwapBuffers(window.getGLFWHandle());
            glfwWaitEvents();
        }
    }
    catch (const std::exception& ex)
    {
        std::cerr << "Error: " << ex.what() << "\n";
        return -1;
    }
    return 0;
}
