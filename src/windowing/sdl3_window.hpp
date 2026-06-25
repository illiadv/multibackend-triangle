#ifndef SDL3_WINDOW_HPP
#define SDL3_WINDOW_HPP
#include "windowing/window.hpp"
#include <SDL3/SDL.h>

class Sdl3Window : public Window
{
public:
    Sdl3Window(int width, int height, const char *title);
    void* GetProcAddress(); 
    bool ShouldClose();
    void SwapBuffers();
    void PollEvents();
    ~Sdl3Window();
private:
    SDL_Window* m_window;
    SDL_GLContext m_context;
    bool m_quit = false;
};

#endif
