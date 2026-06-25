#ifndef WINDOW_HPP
#define WINDOW_HPP

class Window
{
public:
    virtual ~Window() = default;

    virtual void* GetProcAddress() = 0; 
    virtual bool ShouldClose() = 0;
    virtual void SwapBuffers() = 0;
    virtual void PollEvents() = 0;
};

#endif
