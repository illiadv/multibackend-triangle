#include "windowing/glfw_window.hpp"
#include <stdexcept>

GlfwWindow::GlfwWindow(int width, int height, const char *title)
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
    glfwWindowHint(GLFW_SCALE_FRAMEBUFFER, GLFW_TRUE);

    std::string titleStr = title;
    titleStr += (" (GLFW)");
    m_window = glfwCreateWindow(width, height, titleStr.c_str(), NULL, NULL);

    if (m_window == NULL)
    {
	const char *error;
	glfwGetError(&error);
	glfwTerminate();
	throw std::runtime_error(error);
    }

    glfwMakeContextCurrent(m_window);
}

void* GlfwWindow::GetProcAddress()
{
    return (void*)glfwGetProcAddress;
}

bool GlfwWindow::ShouldClose()
{
    return glfwWindowShouldClose(m_window);
}

void GlfwWindow::SwapBuffers()
{
    glfwSwapBuffers(m_window);
}

void GlfwWindow::PollEvents()
{
    glfwPollEvents();
}

GlfwWindow::~GlfwWindow()
{
    glfwTerminate();
}
