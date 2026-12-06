#include <log.h>
#include <window.h>

int main(void)
{
    log_info("Hello from Donkethesia");
    if (initWindow("Dnkthesia", 720, 1280) == WINDOW_NOT_INITIALIZED) {
        log_info("Window Initialization Failed");
    }
    int status = openWindow(); 

    return 0;
}
