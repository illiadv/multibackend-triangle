#include "windowing/window_factory.hpp"
#include <windowing/glfw_window.hpp>

std::unique_ptr<Window> CreateWindow(int width, int height, const char *title)
{
    return std::make_unique<GlfwWindow>(width, height, title);
}
