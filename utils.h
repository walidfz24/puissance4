#ifndef UTILS_H
#define UTILS_H

#ifdef _WIN32
    #include <windows.h>
    #define COLOR_RED FOREGROUND_RED | FOREGROUND_INTENSITY
    #define COLOR_YELLOW FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY
    #define COLOR_DEFAULT FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE
#else
    #define COLOR_RED 31
    #define COLOR_YELLOW 33
    #define COLOR_DEFAULT 0
#endif

void clear_screen(void);
void clear_input_buffer(void);
void set_color(int color);
void reset_color(void);

#endif
