#include "windowing/window_factory.hpp"
#include <windowing/sdl3_window.hpp>

std::unique_ptr<Window> CreateWindow(int width, int height, const char *title)
{
    return std::make_unique<Sdl3Window>(width, height, title);
}
