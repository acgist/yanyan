#ifndef YANYAN_PROTOCOL_NET_TCP_CLIENT_HPP
#define YANYAN_PROTOCOL_NET_TCP_CLIENT_HPP

namespace yanyan::net {

class TCPSocketClient {
public:
    bool Connect();
    bool Send();
    void OnRecv();
    void OnSend();
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_TCP_CLIENT_HPP
