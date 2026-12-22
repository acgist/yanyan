#include "yanyan/thread.hpp"

#include <string>

#if YANYAN_OS_WIN
#include <Windows.h>
#else
#include <pthread.h>
#define THREAD_NAME_MAX_LENGTH 15
#endif

int yanyan::thread::GetThreadSize() {
    return 0;
}

void yanyan::thread::SetThreadName(std::string_view name) {
#if YANYAN_OS_WIN
    std::wstring thread_name(name.begin(), name.end());
    SetThreadDescription(GetCurrentThread(), thread_name.c_str());
#else
    if (name.size() > THREAD_NAME_MAX_LENGTH) {
        std::string thread_name = name.substr(0, THREAD_NAME_MAX_LENGTH);
        pthread_setname_np(pthread_self(), thread_name.c_str());
    } else {
        pthread_setname_np(pthread_self(), name.c_str());
    }
#endif
}
