#include "yanyan/net/transport.hpp"

#if YANYAN_OS_WIN
#include <mswsock.h>
#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

void yanyan::net::CloseSocketFD(SocketFD socket_fd) {
    if (socket_fd == INVALID_SOCKETFD) {
        return;
    }
#if YANYAN_OS_WIN
    ::shutdown(socket_fd, SD_BOTH);
    ::closesocket(socket_fd);
#else
    ::shutdown(socket_fd, SHUT_RDWR);
    ::close(socket_fd);
#endif
}

void yanyan::net::CloseMasterFD(MasterFD master_fd) {
#if YANYAN_OS_WIN
    if (!master_fd) {
        return;
    }
    ::CloseHandle(master_fd);
#else
    if (master_fd == INVALID_SOCKETFD) {
        return;
    }
    ::close(master_fd);
#endif
}
