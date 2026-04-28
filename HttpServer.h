#pragma once

#include "EventLoop.h"
#include "TcpConnection.h"
#include "HttpContext.h"
#include "InetAddress.h"
#include <map>
#include <string>
#include <functional>

class HttpServer {
public:
    HttpServer(EventLoop* loop, const InetAddress& listenAddr);
    ~HttpServer() = default;

    void start();

    // 设置 HTTP 请求回调（用户可以自定义处理逻辑）
    void setHttpCallback(std::function<void(const HttpContext&, Buffer*)> cb) {
        httpCallback_ = std::move(cb);
    }

private:
    void onConnection(const std::shared_ptr<TcpConnection>& conn);
    void onMessage(const std::shared_ptr<TcpConnection>& conn, Buffer* buf);
    void onRequest(const std::shared_ptr<TcpConnection>& conn, const HttpContext& ctx);

    // 默认的 HTTP 处理函数（静态文件 + 简单路由）
    void defaultHttpCallback(const HttpContext& ctx, Buffer* response);

    EventLoop* loop_;
    Socket serverSocket_;
    std::unique_ptr<Channel> acceptChannel_;

    std::map<int, std::shared_ptr<TcpConnection>> connections_;

    std::function<void(const HttpContext&, Buffer*)> httpCallback_;

    // 静态文件根目录
    std::string docRoot_ = "./www";
};