#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cstdint>
#include <functional>
#include <string>

enum class Modifier
{
    None = 0,
    Shift = GLFW_MOD_SHIFT,
    Control = GLFW_MOD_CONTROL,
    Alt = GLFW_MOD_ALT,
    Super = GLFW_MOD_SUPER
};

enum class Action
{
    Release = GLFW_RELEASE,
    Press = GLFW_PRESS,
    Repeat = GLFW_REPEAT
};

enum class ButtonCode
{
    Left = GLFW_MOUSE_BUTTON_LEFT,
    Right = GLFW_MOUSE_BUTTON_RIGHT,
    Middle = GLFW_MOUSE_BUTTON_MIDDLE
};

enum class KeyCode
{
    Unknown = GLFW_KEY_UNKNOWN,
    Space = GLFW_KEY_SPACE,
    Escape = GLFW_KEY_ESCAPE,
    Up = GLFW_KEY_UP,
    Down = GLFW_KEY_DOWN,
    Left = GLFW_KEY_LEFT,
    Right = GLFW_KEY_RIGHT,
    W = GLFW_KEY_W,
    A = GLFW_KEY_A,
    S = GLFW_KEY_S,
    D = GLFW_KEY_D,
    Num1 = GLFW_KEY_1,
    Num2 = GLFW_KEY_2
};

class ViewerWindow
{
public:
    using KeyCallback = std::function<void(KeyCode, Action, Modifier)>;
    using MouseButtonCallback = std::function<void(ButtonCode, Action, Modifier, double, double)>;
    using CursorPosCallback = std::function<void(double, double)>;
    using ScrollCallback = std::function<void(double, double)>;

    ViewerWindow(const std::string& title, uint32_t width, uint32_t height);
    ~ViewerWindow();

    GLFWwindow* getGLFWHandle() const;
    uint32_t getWidth() const;
    uint32_t getHeight() const;

    void setKeyCallback(const KeyCallback& callback);
    void setMouseButtonCallback(const MouseButtonCallback& callback);
    void setCursorPosCallback(const CursorPosCallback& callback);
    void setScrollCallback(const ScrollCallback& callback);

private:
    friend void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    friend void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    friend void cursorCallback(GLFWwindow* window, double xpos, double ypos);
    friend void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    friend void framebufferSizeCallback(GLFWwindow* window, int width, int height);

    GLFWwindow* m_ptrHandle = nullptr;
    uint32_t m_width = 0;
    uint32_t m_height = 0;

    KeyCallback m_keyCallback;
    MouseButtonCallback m_mouseButtonCallback;
    CursorPosCallback m_cursorPosCallback;
    ScrollCallback m_scrollCallback;
};
