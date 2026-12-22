#ifndef YANYAN_PROTOCOL_NET_TRANSPORT_HPP
#define YANYAN_PROTOCOL_NET_TRANSPORT_HPP

#ifdef YANYAN_OS_WIN
#include <winsock2.h>

using SocketFD = SOCKET;
constexpr SocketFD INVALID_SOCKETFD = INVALID_SOCKET;
using MasterFD = HANDLE;
#else
using SocketFD = int;
constexpr SocketFD INVALID_SOCKETFD = -1;
using MasterFD = int;
#endif

namespace yanyan::net {

void SetBlock(SocketFD fd);
void SetNonBlock(SocketFD fd);
void CloseSocketFD(SocketFD fd);
void CloseMasterFD(MasterFD fd);

struct SocketConnection {
    SocketFD fd = INVALID_SOCKETFD;
};

class SocketTransport {
public:
    void Close();
private:
    SocketFD fd = INVALID_SOCKETFD;
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_TRANSPORT_HPP
