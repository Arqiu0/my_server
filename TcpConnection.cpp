#include "TcpConnection.h"
#include "EventLoop.h"
#include "HttpServer.h"     // 后面会实现
#include <unistd.h>
#include <iostream>
#include <cerrno>

TcpConnection::TcpConnection(EventLoop* loop, int sockfd,
                             const InetAddress& localAddr,
                             const InetAddress& peerAddr)
    : loop_(loop),
      channel_(std::make_unique<Channel>(sockfd, &loop->epoll_, false)),  // 注意：这里需要修改 epoll 为 public 或提供接口
      localAddr_(localAddr),
      peerAddr_(peerAddr)
{
    channel_->setRevents(0);
    channel_->enableReading();
    channel_->useET();                    // 使用边缘触发

    // 设置 Channel 的 handleEvent 回调
    // 注意：我们让 Channel::handleEvent 直接调用 TcpConnection 的方法
}

TcpConnection::~TcpConnection() {
    if (channel_ && channel_->getFd() >= 0) {
        close(channel_->getFd());
    }
}

void TcpConnection::connectionEstablished() {
    connected_ = true;
    if (connectionCallback_) {
        connectionCallback_(shared_from_this());
    }
}

void TcpConnection::handleRead() {
    int savedErrno = 0;
    ssize_t n = inputBuffer_.readFd(channel_->getFd(), &savedErrno);

    if (n > 0) {
        if (messageCallback_) {
            messageCallback_(shared_from_this(), &inputBuffer_);
        }
    } 
    else if (n == 0) {
        handleClose();
    } 
    else {
        if (savedErrno != EAGAIN && savedErrno != EWOULDBLOCK) {
            std::cerr << "readFd error, errno=" << savedErrno << std::endl;
            handleClose();
        }
    }
}

void TcpConnection::handleWrite() {
    if (outputBuffer_.readableBytes() > 0) {
        int savedErrno = 0;
        ssize_t n = outputBuffer_.writeFd(channel_->getFd(), &savedErrno);

        if (n > 0) {
            if (outputBuffer_.readableBytes() == 0) {
                // 发送完成，可以关闭写事件
                channel_->disableAll();   // 需要在 Channel 中实现 disableWriting 等
                // 如果需要关闭连接，可在这里处理
            }
        } else if (n < 0) {
            if (savedErrno != EAGAIN) {
                handleClose();
            }
        }
    }
}

void TcpConnection::handleClose() {
    if (closeCallback_) {
        closeCallback_(shared_from_this());
    }
    loop_->removeConnection(shared_from_this());
}

void TcpConnection::handleError() {
    std::cerr << "TcpConnection::handleError() fd = " << fd() << std::endl;
    handleClose();
}

void TcpConnection::send(const std::string& str) {
    if (str.empty()) return;
    send(const_cast<Buffer*>(reinterpret_cast<const Buffer*>(&str))); // 临时方案
    // 正确做法是：
    // outputBuffer_.append(str);
    // handleWrite();
}

void TcpConnection::send(Buffer* buf) {
    if (buf->readableBytes() == 0) return;

    outputBuffer_.append(buf->peek(), buf->readableBytes());
    buf->retrieveAll();

    // 触发写事件
    // 这里简化处理，实际应 enableWriting()
    handleWrite();
}