#include "yanyan/config.hpp"
#include "yanyan/log.hpp"

#include <atomic>
#include <csignal>
#include <cstring>
#include <thread>

#if YANYAN_OS_WIN
#include <Windows.h>
#endif

static volatile std::sig_atomic_t yanyan_signal {0};

#if YANYAN_OS_WIN
static BOOL WINAPI on_signal(DWORD type) {
    switch (type) {
    case CTRL_C_EVENT:
    case CTRL_BREAK_EVENT:
    case CTRL_CLOSE_EVENT:
    case CTRL_LOGOFF_EVENT:
    case CTRL_SHUTDOWN_EVENT: yanyan_signal = 1; return TRUE;
    default: return FALSE;
    }
}
#else
static void on_signal(int sig) {
    yanyan_signal = sig;
}
#endif

static void install_signal_handler() {
#if YANYAN_OS_WIN
    ::SetConsoleCtrlHandler(on_signal, TRUE);
#else
    struct sigaction pipe_sa {};
    pipe_sa.sa_handler = SIG_IGN;
    sigemptyset(&pipe_sa.sa_mask);
    pipe_sa.sa_flags = 0;
    sigaction(SIGPIPE, &pipe_sa, nullptr);
    struct sigaction quit_sa {};
    quit_sa.sa_flags = SA_RESTART;
    quit_sa.sa_handler = on_signal;
    sigemptyset(&quit_sa.sa_mask);
    sigaction(SIGHUP, &quit_sa, nullptr);
    sigaction(SIGINT, &quit_sa, nullptr);
    sigaction(SIGTERM, &quit_sa, nullptr);
#endif
}

int main(int argc, char* argv[]) {
#if YANYAN_OS_WIN
    SetConsoleOutputCP(CP_UTF8);
#endif
    YY_LOG_I("Yanyan Server: %s", YANYAN_VERSION);
    install_signal_handler();
    if (!yanyan::config::Load()) {
        return 1;
    }
    if (yanyan_signal != 0) {
        return 0;
    }
    std::atomic<bool> running {true};
    std::atomic<bool> success {true};
    // std::jthread server_thread([&running, &success]() {
    //     // yanyan::env::set_thread_name("rest-server");
    //     try {
    //         success.store(yanyan::rest::open(), std::memory_order_release);
    //     } catch (const std::exception& e) {
    //         YY_LOG_E("注册REST服务异常: %s", e.what());
    //         success.store(false, std::memory_order_release);
    //     } catch (...) {
    //         YY_LOG_E("注册REST服务异常");
    //         success.store(false, std::memory_order_release);
    //     }
    //     running.store(false, std::memory_order_release);
    // });
    // while (yanyan_signal == 0 && running.load(std::memory_order_acquire)) {
    //     std::this_thread::sleep_for(std::chrono::milliseconds(200));
    // }
    // if (running.load(std::memory_order_acquire)) {
    //     yanyan::rest::stop();
    // }
    // if (server_thread.joinable()) {
    //     server_thread.join();
    // }
    // yanyan::stop();
    return success.load(std::memory_order_acquire) ? 0 : 1;
}
