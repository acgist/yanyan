#ifndef YANYAN_PROTOCOL_METRICS_HPP
#define YANYAN_PROTOCOL_METRICS_HPP

#include <cinttypes>
#include <string>

namespace yanyan::media {

struct Metrics {
    struct Info {
        std::string client;
        uint64_t connect_time;
    } info;
    struct Perf {
        uint64_t loss;
        uint64_t latency;
        uint64_t bitrate;
        uint64_t traffic;
    } perf;
};

} // namespace yanyan::media

#endif // YANYAN_PROTOCOL_METRICS_HPP
