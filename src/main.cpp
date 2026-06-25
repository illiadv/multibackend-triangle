#include <memory>
#include <stdio.h>

#include "core/renderer.hpp"
#include "glad/gl.h"
#include "windowing/window_factory.hpp"


int main() {

    auto window = CreateWindow(800, 600, "triagnle");

    int version = gladLoadGL((GLADloadfunc)window->GetProcAddress());
    if (version == 0) {
        printf("Failed to initialize OpenGL context\n");
        return -1;
    }

    printf("Loaded OpenGL %d.%d\n", GLAD_VERSION_MAJOR(version), GLAD_VERSION_MINOR(version));

    Renderer renderer;

    while (!window->ShouldClose()) {

	renderer.Draw();

	window->SwapBuffers();
	window->PollEvents();
    }

}
