// listen
// connect->buffer->router->broadcast connect send recv
// 定时任务超时检测
// 多线程复用epoll
// transport_list
// 这里直接屏蔽操作系统
// epoll_wait多线程复用
// 转发使用协程
// SocketConn
#ifndef YANYAN_PROTOCOL_NET_SERVER_HPP
#define YANYAN_PROTOCOL_NET_SERVER_HPP

namespace yanyan::net {

class SocketServer {
public:
    bool Bind();
};

} // namespace yanyan::net

#endif // YANYAN_PROTOCOL_NET_SERVER_HPP
