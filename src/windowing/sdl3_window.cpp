#include "windowing/sdl3_window.hpp"
#include <stdexcept>

Sdl3Window::Sdl3Window(int width, int height, const char *title)
{
    if( SDL_Init(SDL_INIT_VIDEO) == false )
    {
        throw std::runtime_error(SDL_GetError());
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_WindowFlags window_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    std::string titleStr = title;
    titleStr += (" (SDL3)");
    m_window = SDL_CreateWindow(titleStr.c_str(), width, height, window_flags);
    if(m_window == nullptr)
    {
        throw std::runtime_error(SDL_GetError());
    }
    m_context = SDL_GL_CreateContext(m_window);
    if (m_context == nullptr)
    {
        throw std::runtime_error(SDL_GetError());
    }

    SDL_GL_MakeCurrent(m_window, m_context);
}

void* Sdl3Window::GetProcAddress()
{
    return (void*)SDL_GL_GetProcAddress;
}

bool Sdl3Window::ShouldClose()
{
    return m_quit;
}

void Sdl3Window::SwapBuffers()
{
    SDL_GL_SwapWindow(m_window);
}

void Sdl3Window::PollEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
	if (event.type == SDL_EVENT_QUIT) {
            m_quit = true;
        }
    }
}

Sdl3Window::~Sdl3Window()
{
    SDL_GL_DestroyContext(m_context);
    SDL_DestroyWindow(m_window);
    SDL_Quit();
}
