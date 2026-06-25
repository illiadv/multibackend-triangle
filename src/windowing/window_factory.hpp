#ifndef WINDOW_FACTORY_H
#define WINDOW_FACTORY_H

#include <memory>
#include <windowing/window.hpp>

std::unique_ptr<Window> CreateWindow(int width, int height, const char *title);

#endif
