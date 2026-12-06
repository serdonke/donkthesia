#include "window.h"

#define GL_GLEXT_PROTOTYPES
#define GLFW_INCLUDE_GLCOREARB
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

    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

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
    log_info("OpenGL Initialized: \n\tVersion: %s\n\tVendor: %s\n\tRenderer: "
             "%s\n\tGLSL Version: %s",
             glGetString(GL_VERSION), glGetString(GL_VENDOR),
             glGetString(GL_RENDERER),
             glGetString(GL_SHADING_LANGUAGE_VERSION));

    while (!glfwWindowShouldClose(currentWindow.window)) {
        glfwSwapBuffers(currentWindow.window);
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
        glfwPollEvents();
    }
    glfwTerminate();
    return WINDOW_CLOSED_SUCCESSFULLY;
}
