#ifndef YANYAN_PROTOCOL_NET_UDP_SERVER_HPP
#define YANYAN_PROTOCOL_NET_UDP_SERVER_HPP

namespace yanyan::net {

class UDPSocketServer {
public:
    bool Send();
    void OnRecv();
    void OnSend();
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_UDP_SERVER_HPP
