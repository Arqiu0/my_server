#include "EventLoop.h"
#include "TcpConnection.h"
#include "Channel.h"
#include <iostream>
#include <cassert>

EventLoop::EventLoop() {
    threadPool_.start();        // 启动线程池
    std::cout << "EventLoop created\n";
}

EventLoop::~EventLoop() {
    quit();
    threadPool_.stop();
}

void EventLoop::loop() {
    looping_ = true;
    while (!quit_) {
        auto activeChannels = epoll_.loop();   // 阻塞等待

        for (Channel* channel : activeChannels) {
            channel->handleEvent(nullptr);   // TcpConnection 中会自己处理，不需要传 server_socket
        }
    }
    looping_ = false;
}

void EventLoop::quit() {
    quit_ = true;
    // 如需立即唤醒 epoll_wait，可在未来添加 wakeup 机制
}

void EventLoop::updateChannel(Channel* channel) {
    epoll_.updateChannel(channel);
}

void EventLoop::removeChannel(Channel* channel) {
    epoll_.removeSocket(channel->getFd());
}

void EventLoop::runInThreadPool(std::function<void()> cb) {
    if (cb) {
        threadPool_.run(std::move(cb));
    }
}

void EventLoop::addConnection(std::shared_ptr<TcpConnection> conn) {
    int fd = conn->fd();
    connections_[fd] = std::move(conn);
}

void EventLoop::removeConnection(const std::shared_ptr<TcpConnection>& conn) {
    int fd = conn->fd();
    if (connections_.find(fd) != connections_.end()) {
        connections_.erase(fd);
        std::cout << "Connection fd=" << fd << " removed from EventLoop\n";
    }
}

epoll* EventLoop::get_ep(){
    return &epoll_;
}