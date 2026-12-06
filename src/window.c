#include "window.h"
#include <GLFW/glfw3.h>

typedef struct DonkWindow {
    size_t height;
    size_t width;
    const char *title;
    GLFWwindow *window;
} DonkWindow;

static DonkWindow currentWindow;

void ErrorCallback(int err, const char *msg)
{
    log_error("GLFW error: %x with message %s", err, msg);
}

int initWindow(const char *title, size_t height, size_t width)
{
    glfwSetErrorCallback(ErrorCallback);

    if (!glfwInit()) {
        return WINDOW_NOT_INITIALIZED;
    }
    currentWindow.width  = width;
    currentWindow.height = height;
    currentWindow.title  = title;

    currentWindow.window =
        glfwCreateWindow((int)currentWindow.width, (int)currentWindow.height,
                         currentWindow.title, NULL, NULL);

    return WINDOW_INITIALIZED_SUCCESSFULLY;
}

int openWindow(void)
{

    if (!currentWindow.window) {
        return WINDOW_NOT_INITIALIZED;
    }

    glfwMakeContextCurrent(currentWindow.window);

    while (!glfwWindowShouldClose(currentWindow.window)) {
        glfwSwapBuffers(currentWindow.window);
        glfwPollEvents();
    }
    glfwTerminate();
    return WINDOW_CLOSED_SUCCESSFULLY;
}
