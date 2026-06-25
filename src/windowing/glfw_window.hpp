#ifndef GLFW_WINDOW_HPP
#define GLFW_WINDOW_HPP
#include "windowing/window.hpp"
#include <GLFW/glfw3.h>

class GlfwWindow : public Window
{
public:
    GlfwWindow(int width, int height, const char *title);
    void* GetProcAddress(); 
    bool ShouldClose();
    void SwapBuffers();
    void PollEvents();
    ~GlfwWindow();
private:
    GLFWwindow *m_window = nullptr;
};

#endif
