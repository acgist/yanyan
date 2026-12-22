#ifndef YANYAN_PROTOCOL_LOG_HPP
#define YANYAN_PROTOCOL_LOG_HPP

#include <cinttypes>
#include <source_location>

#if defined(__GNUC__) || defined(__clang__)
#define YY_LOG_FORMAT(...) __attribute__((format(printf, 3, 4)))
#else
#define YY_LOG_FORMAT(...)
#endif

namespace yanyan::log {

enum class Level {
    D,
    I,
    W,
    E,
};

YY_LOG_FORMAT()
void log(Level level, const std::source_location& loc, const char* fmt, ...);

void set_log_level(Level level);

} // namespace yanyan::log

// clang-format off
#if YANYAN_DEBUG
#define YY_LOG_D(fmt, ...) yanyan::log::log(yanyan::log::Level::D, std::source_location::current(), fmt, ##__VA_ARGS__)
#else
#define YY_LOG_D(fmt, ...) do { } while (0)
#endif
#define YY_LOG_I(fmt, ...) yanyan::log::log(yanyan::log::Level::I, std::source_location::current(), fmt, ##__VA_ARGS__)
#define YY_LOG_W(fmt, ...) yanyan::log::log(yanyan::log::Level::W, std::source_location::current(), fmt, ##__VA_ARGS__)
#define YY_LOG_E(fmt, ...) yanyan::log::log(yanyan::log::Level::E, std::source_location::current(), fmt, ##__VA_ARGS__)
// clang-format on

#endif // YANYAN_PROTOCOL_LOG_HPP
