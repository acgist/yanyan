#ifndef YANYAN_PROTOCOL_NET_TCP_SERVER_HPP
#define YANYAN_PROTOCOL_NET_TCP_SERVER_HPP

namespace yanyan::net {

class TCPSocketServer {
public:
    bool Accept();
    bool Send();
    void OnRecv();
    void OnSend();
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_TCP_SERVER_HPP
