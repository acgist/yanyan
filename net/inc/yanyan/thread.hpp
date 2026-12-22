#ifndef YANYAN_PROTOCOL_THREAD_HPP
#define YANYAN_PROTOCOL_THREAD_HPP

#include <string_view>

namespace yanyan::thread {

int GetThreadSize();
void SetThreadName(std::string_view name);

} // namespace yanyan::thread

#endif // YANYAN_PROTOCOL_THREAD_HPP
