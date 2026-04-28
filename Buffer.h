#pragma once

#include <vector>
#include <string>
#include <cstddef>
#include <algorithm>

class Buffer {
public:
    static const size_t kInitialSize = 1024;
    static const size_t kPrependSize = 8;   // 预留空间，用于 prepend

    Buffer();
    
    // 返回可读数据长度
    // Buffer.h 中添加
    Buffer& operator<<(const std::string& str);
    Buffer& operator<<(const char* str);
    size_t readableBytes() const { return writerIndex_ - readerIndex_; }
    // 返回可写空间长度
    size_t writableBytes() const { return buffer_.size() - writerIndex_; }
    // 返回 prependable 空间
    size_t prependableBytes() const { return readerIndex_; }

    const char* peek() const { return begin() + readerIndex_; }
    const char* beginWrite() const { return begin() + writerIndex_; }
    char* beginWrite() { return begin() + writerIndex_; }

    void retrieve(size_t len);                    // 取出 len 字节
    void retrieveAll();                           // 清空所有可读数据
    std::string retrieveAllAsString();

    void append(const char* data, size_t len);
    void append(const std::string& str);
    void append(const void* data, size_t len);

    void prepend(const void* data, size_t len);

    // 从 fd 读取数据到 buffer（非阻塞）
    ssize_t readFd(int fd, int* savedErrno);
    // 从 buffer 写入数据到 fd
    ssize_t writeFd(int fd, int* savedErrno);

private:
    char* begin() { return &*buffer_.begin(); }
    const char* begin() const { return &*buffer_.begin(); }

    void makeSpace(size_t len);

private:
    std::vector<char> buffer_;
    size_t readerIndex_ = kPrependSize;
    size_t writerIndex_ = kPrependSize;
};