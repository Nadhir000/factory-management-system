//to make it used in both window or linux
#ifndef CROSS_PLATFORM_SLEEP_H
#define CROSS_PLATFORM_SLEEP_H
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
void mySleep(int seconds) {
#ifdef _WIN32
    Sleep(seconds * 1000);//windows uses ms
#else
    sleep(seconds);
#endif
}

#endif 
