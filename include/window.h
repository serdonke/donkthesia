#ifndef WINDOW_H
#define WINDOW_H
#include <log.h>
#include <GLFW/glfw3.h>

#define WINDOW_INITIALIZED_SUCCESSFULLY 0X00000000
#define WINDOW_NOT_INITIALIZED          0X0000001
#define WINDOW_CLOSED_SUCCESSFULLY      0X00000002
#define WINDOW_CLOSED_UNSUCCESSFULLY    0X00000003

void ErrorCallback(int err, const char* msg);
int initWindow(const char* title, size_t height, size_t width);
int openWindow(void);
#endif
