#pragma once

#include "Buffer.h"
#include "InetAddress.h"
#include "Channel.h"
#include <memory>
#include <functional>

class EventLoop;
class HttpServer;

class TcpConnection : public std::enable_shared_from_this<TcpConnection> {
public:
    using ConnectionCallback = std::function<void(const std::shared_ptr<TcpConnection>&)>;
    using MessageCallback = std::function<void(const std::shared_ptr<TcpConnection>&, Buffer*)>;
    using CloseCallback = std::function<void(const std::shared_ptr<TcpConnection>&)>;

    TcpConnection(EventLoop* loop, int sockfd, const InetAddress& localAddr, const InetAddress& peerAddr);
    ~TcpConnection();

    int fd() const { return channel_->getFd(); }
    void setHttpServer(HttpServer* server) { httpServer_ = server; }

    void connectionEstablished();   // 连接建立后调用
    void handleRead();
    void handleWrite();
    void handleClose();

    void send(const std::string& message);
    void send(Buffer* buf);

    void setConnectionCallback(ConnectionCallback cb) { connectionCallback_ = std::move(cb); }
    void setMessageCallback(MessageCallback cb) { messageCallback_ = std::move(cb); }
    void setCloseCallback(CloseCallback cb) { closeCallback_ = std::move(cb); }

private:
    void shutdownInLoop();

    EventLoop* loop_;
    std::unique_ptr<Channel> channel_;
    Buffer inputBuffer_;
    Buffer outputBuffer_;

    InetAddress localAddr_;
    InetAddress peerAddr_;

    HttpServer* httpServer_ = nullptr;

    ConnectionCallback connectionCallback_;
    MessageCallback messageCallback_;
    CloseCallback closeCallback_;

    bool connected_ = false;
};