#include "ViewerWindow.h"
#include <stdexcept>

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    auto* viewer = static_cast<ViewerWindow*>(glfwGetWindowUserPointer(window));
    if (viewer && viewer->m_keyCallback)
    {
        viewer->m_keyCallback(
            static_cast<KeyCode>(key),
            static_cast<Action>(action),
            static_cast<Modifier>(mods)
        );
    }
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    auto* viewer = static_cast<ViewerWindow*>(glfwGetWindowUserPointer(window));
    if (viewer && viewer->m_mouseButtonCallback)
    {
        double xpos = 0.0, ypos = 0.0;
        glfwGetCursorPos(window, &xpos, &ypos);
        viewer->m_mouseButtonCallback(
            static_cast<ButtonCode>(button),
            static_cast<Action>(action),
            static_cast<Modifier>(mods),
            xpos,
            ypos
        );
    }
}

void cursorCallback(GLFWwindow* window, double xpos, double ypos)
{
    auto* viewer = static_cast<ViewerWindow*>(glfwGetWindowUserPointer(window));
    if (viewer && viewer->m_cursorPosCallback)
    {
        viewer->m_cursorPosCallback(xpos, ypos);
    }
}

void scrollCallback(GLFWwindow* window, double xoffset, double yoffset)
{
    auto* viewer = static_cast<ViewerWindow*>(glfwGetWindowUserPointer(window));
    if (viewer && viewer->m_scrollCallback)
    {
        viewer->m_scrollCallback(xoffset, yoffset);
    }
}

void framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    auto* viewer = static_cast<ViewerWindow*>(glfwGetWindowUserPointer(window));
    if (viewer)
    {
        viewer->m_width = static_cast<uint32_t>(width);
        viewer->m_height = static_cast<uint32_t>(height);
    }
}

ViewerWindow::ViewerWindow(const std::string& title, uint32_t width, uint32_t height)
    : m_width(width), m_height(height)
{
    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW");

    m_ptrHandle = glfwCreateWindow(static_cast<int>(width), static_cast<int>(height), title.c_str(), nullptr, nullptr);
    if (!m_ptrHandle)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(m_ptrHandle);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        glfwDestroyWindow(m_ptrHandle);
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }

    glfwSetWindowUserPointer(m_ptrHandle, this);
    glfwSetKeyCallback(m_ptrHandle, &keyCallback);
    glfwSetMouseButtonCallback(m_ptrHandle, &mouseButtonCallback);
    glfwSetCursorPosCallback(m_ptrHandle, &cursorCallback);
    glfwSetScrollCallback(m_ptrHandle, &scrollCallback);
    glfwSetFramebufferSizeCallback(m_ptrHandle, &framebufferSizeCallback);
}

ViewerWindow::~ViewerWindow()
{
    if (m_ptrHandle)
    {
        glfwDestroyWindow(m_ptrHandle);
        m_ptrHandle = nullptr;
    }
    glfwTerminate();
}

GLFWwindow* ViewerWindow::getGLFWHandle() const { return m_ptrHandle; }
uint32_t ViewerWindow::getWidth() const { return m_width; }
uint32_t ViewerWindow::getHeight() const { return m_height; }

void ViewerWindow::setKeyCallback(const KeyCallback& callback) { m_keyCallback = callback; }
void ViewerWindow::setMouseButtonCallback(const MouseButtonCallback& callback) { m_mouseButtonCallback = callback; }
void ViewerWindow::setCursorPosCallback(const CursorPosCallback& callback) { m_cursorPosCallback = callback; }
void ViewerWindow::setScrollCallback(const ScrollCallback& callback) { m_scrollCallback = callback; }
