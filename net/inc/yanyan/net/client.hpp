// connect connect_timeout
// 定时任务超时检测
// 复用epoll
#ifndef YANYAN_PROTOCOL_NET_CLIENT_HPP
#define YANYAN_PROTOCOL_NET_CLIENT_HPP

namespace yanyan::net {

class SocketClient {
public:
    enum class State {
        CONNECTING,
        CONNECTED,
        CLOSED,
    };
private:
    State state = State::CONNECTING;
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_CLIENT_HPP
