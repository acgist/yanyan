#ifndef YANYAN_PROTOCOL_NET_WORKER_HPP
#define YANYAN_PROTOCOL_NET_WORKER_HPP

#include <atomic>
#include <mutex>
#include <thread>
#include <vector>

#include "yanyan/net/transport.hpp"

namespace yanyan::net {

class Master {
public:
    Master(Master&&) = delete;
    Master(const Master&) = delete;
    Master& operator=(Master&&) = delete;
    Master& operator=(const Master&) = delete;
    ~Master();

    void Run();
    bool Init();
    void Stop();
    void CreateServer();
    bool Register(SocketFD socket_fd);
    static Master& GetInstance();
private:
    Master() = default;

    std::mutex mutex;
    std::atomic<bool> running {false};
    std::vector<MasterFD> masters;
    std::vector<std::jthread> workers;
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_WORKER_HPP
