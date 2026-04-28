#pragma once

#include "epoll.h"
#include "ThreadPool.h"
#include <map>
#include <memory>
#include <functional>

class Channel;
class TcpConnection;

class EventLoop {
public:
    EventLoop();
    ~EventLoop();

    void loop();
    void quit();

    void updateChannel(Channel* channel);
    void removeChannel(Channel* channel);

    // 将耗时任务扔到线程池中执行
    void runInThreadPool(std::function<void()> cb);

    // 添加/移除 TcpConnection 管理
    void addConnection(std::shared_ptr<TcpConnection> conn);
    void removeConnection(const std::shared_ptr<TcpConnection>& conn);

    epoll* get_ep();
    epoll epoll_;
private:
    
    ThreadPool threadPool_;

    std::map<int, std::shared_ptr<TcpConnection>> connections_;  // fd -> TcpConnection

    bool quit_ = false;
    bool looping_ = false;
};