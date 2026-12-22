#ifndef YANYAN_PROTOCOL_NET_UDP_CLIENT_HPP
#define YANYAN_PROTOCOL_NET_UDP_CLIENT_HPP

namespace yanyan::net {

class UDPSocketClient {
public:
    bool Send();
    void OnSend();
    void OnRecv();
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_UDP_CLIENT_HPP
