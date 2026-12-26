#include "../include/log.h"
#include <cstdio>
#include <ctime>

void Log::vlog(LogLevel level, const char* tag, const char* text, va_list args) {
    char buffer[4096];
    int len = vsnprintf(buffer, sizeof(buffer), text, args);
    if (len > sizeof(buffer))
        len = sizeof(buffer);
    while (len > 0 && (buffer[len - 1] == '\r' || buffer[len - 1] == '\n'))
        buffer[--len] = '\0';

    char tbuf[128];
    tbuf[0] = '\0';

    time_t t = time(nullptr);
    tm tm;
#ifdef _WIN32
    // MinGW-w64 does not expose localtime_r; use the Windows variant.
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    strftime(tbuf, sizeof(tbuf), "%H:%M:%S", &tm);
    printf("%s %-5s [%s] %s\n", tbuf, getLogLevelString(level), tag, buffer);
    fflush(stdout);
}