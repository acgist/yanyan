#include "yanyan/log.hpp"

#include <array>
#include <cinttypes>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>
#include <atomic>

#if YANYAN_OS_WIN
#include <Windows.h>
#else
#include <sys/syscall.h>
#include <unistd.h>
#endif

#ifdef YANYAN_LOG_LEVEL
inline static std::atomic<yanyan::log::Level> yanyan_level = yanyan::log::Level::YANYAN_LOG_LEVEL;
#else
inline static std::atomic<yanyan::log::Level> yanyan_level = yanyan::log::Level::D;
#endif

inline static constexpr int MESSAGE_SIZE = 2048;

inline static uint64_t thread_id() {
#if YANYAN_OS_WIN
    return static_cast<uint64_t>(GetCurrentThreadId());
#else
    return static_cast<uint64_t>(syscall(SYS_gettid));
#endif
}

inline static const char* format_level(yanyan::log::Level level) {
    switch (level) {
    case yanyan::log::Level::D: return "D";
    case yanyan::log::Level::I: return "I";
    case yanyan::log::Level::W: return "W";
    case yanyan::log::Level::E: return "E";
    default: return "?";
    }
}

void yanyan::log::set_log_level(yanyan::log::Level level) {
    yanyan_level.store(level);
}

void yanyan::log::log(Level level, const std::source_location& loc, const char* fmt, ...) {
    if (level < yanyan_level.load()) {
        return;
    }
    // 日志时间
    // clang-format off
    thread_local char        time_buf[16] = {};
    thread_local std::time_t time_old     = 0;
    // clang-format on
    time_t time_now = std::time(nullptr);
    if (time_now != time_old) {
        time_old = time_now;
        struct tm time_tm {};
#if YANYAN_OS_WIN
        ::localtime_s(&time_tm, &time_now);
#else
        std::localtime_r(&time_now, &time_tm);
#endif
        ::strftime(time_buf, sizeof(time_buf), "%m-%d %H:%M:%S", &time_tm);
    }
    // 文件名称
    const char* file = loc.file_name();
#if YANYAN_OS_WIN
    const char* name = std::strrchr(file, '\\');
#else
    const char* name = std::strrchr(file, '/');
#endif
    if (name == nullptr) {
        name = file;
    } else {
        name++;
    }
    // 日志内容
    thread_local std::array<char, MESSAGE_SIZE> message {};
    va_list ap;
    va_start(ap, fmt);
    int ret = std::vsnprintf(message.data(), message.size(), fmt, ap);
    va_end(ap);
    if (ret < 0) {
        message[0] = 'E';
        message[1] = 'R';
        message[2] = 'R';
        message[3] = 'O';
        message[4] = 'R';
        message[5] = '\0';
    } else if (static_cast<size_t>(ret) >= message.size()) {
        message[message.size() - 4] = '.';
        message[message.size() - 3] = '.';
        message[message.size() - 2] = '.';
        message[message.size() - 1] = '\0';
    }
    thread_local uint64_t tid = thread_id();
    FILE* stream = nullptr;
#if YANYAN_DEBUG
    if (level == yanyan::log::Level::D || level == yanyan::log::Level::I) {
#else
    if (level == yanyan::log::Level::I) {
#endif
        stream = stdout;
    } else {
        stream = stderr;
    }
    std::fprintf(
        stream, "[%s] %s [%" PRIu64 "] %-16s:%4u | %s\n", format_level(level), time_buf, tid, name, loc.line(), message.data()
    );
}
