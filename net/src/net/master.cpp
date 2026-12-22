#include "yanyan/net/worker.hpp"

#if YANYAN_OS_WIN
#include <winsock2.h>
#include <ws2tcpip.h>
#endif

#include "yanyan/log.hpp"
#include "yanyan/thread.hpp"

yanyan::net::Master::~Master() {
    this->Stop();
}

bool yanyan::net::Master::Init() {
#if YANYAN_OS_WIN
    WSADATA wsa {};
    if (::WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        YY_LOG_W("WSAStartup加载失败");
        return false;
    }
#endif
    {
        const int thread_size = yanyan::thread::GetThreadSize();
        std::lock_guard<std::mutex> lock(this->mutex);
        for (int i = 0; i < thread_size; ++i) {
#if YANYAN_OS_WIN
            MasterFD master_fd = ::CreateIoCompletionPort(INVALID_HANDLE_VALUE, nullptr, 0, 0);
            if (!master_fd) {
                YY_LOG_W("打开IOCP失败: %lu", ::GetLastError());
                return false;
            }
#else
            MasterFD master_fd = ::epoll_create1(EPOLL_CLOEXEC);
            if (master_fd < 0) {
                YY_LOG_W("打开epoll失败: %d", master_fd);
                return false;
            }
#endif
            this->masters.push_back(master_fd);
        }
        YY_LOG_I("打开句柄数量: %zu", this->masters.size());
    }
    return true;
}

void yanyan::net::Master::Stop() {
    if (!this->running.exchange(false)) {
        return;
    }
    YY_LOG_I("关闭Master线程");
    {
        std::lock_guard<std::mutex> lock(this->mutex);
        for (auto& worker : this->workers) {
            worker.join();
        }
        this->workers.clear();
        for (auto& master_fd : this->masters) {
            CloseMasterFD(master_fd);
        }
        this->masters.clear();
    }

#if YANYAN_OS_WIN
    ::WSACleanup();
#endif
}

yanyan::net::Master& yanyan::net::Master::GetInstance() {
    static Master instance;
    return instance;
}
