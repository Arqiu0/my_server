#include "Buffer.h"
#include <unistd.h>
#include <sys/uio.h>
#include <cstring>
#include <cerrno>

Buffer::Buffer() {
    buffer_.resize(kInitialSize);
}

void Buffer::retrieve(size_t len) {
    if (len < readableBytes()) {
        readerIndex_ += len;
    } else {
        retrieveAll();
    }
}

void Buffer::retrieveAll() {
    readerIndex_ = kPrependSize;
    writerIndex_ = kPrependSize;
}

std::string Buffer::retrieveAllAsString() {
    std::string str(peek(), readableBytes());
    retrieveAll();
    return str;
}

void Buffer::append(const char* data, size_t len) {
    makeSpace(len);
    std::copy(data, data + len, beginWrite());
    writerIndex_ += len;
}

void Buffer::append(const std::string& str) {
    append(str.data(), str.size());
}

void Buffer::append(const void* data, size_t len) {
    append(static_cast<const char*>(data), len);
}

void Buffer::prepend(const void* data, size_t len) {
    if (len > prependableBytes()) return;
    readerIndex_ -= len;
    std::copy(static_cast<const char*>(data), 
              static_cast<const char*>(data) + len, 
              begin() + readerIndex_);
}

void Buffer::makeSpace(size_t len) {
    if (writableBytes() < len) {
        if (prependableBytes() + writableBytes() < len + kPrependSize) {
            buffer_.resize(writerIndex_ + len);
        } else {
            // 移动已有数据到前面
            size_t readable = readableBytes();
            std::copy(begin() + readerIndex_,
                      begin() + writerIndex_,
                      begin() + kPrependSize);
            readerIndex_ = kPrependSize;
            writerIndex_ = readerIndex_ + readable;
        }
    }
}

ssize_t Buffer::readFd(int fd, int* savedErrno) {
    char extrabuf[65536];
    struct iovec vec[2];

    const size_t writable = writableBytes();
    vec[0].iov_base = beginWrite();
    vec[0].iov_len = writable;
    vec[1].iov_base = extrabuf;
    vec[1].iov_len = sizeof(extrabuf);

    const int iovcnt = (writable < sizeof(extrabuf)) ? 2 : 1;
    ssize_t n = readv(fd, vec, iovcnt);

    if (n < 0) {
        *savedErrno = errno;
    } else if (static_cast<size_t>(n) <= writable) {
        writerIndex_ += n;
    } else {
        writerIndex_ = buffer_.size();
        append(extrabuf, n - writable);
    }
    return n;
}

ssize_t Buffer::writeFd(int fd, int* savedErrno) {
    ssize_t n = ::write(fd, peek(), readableBytes());
    if (n < 0) {
        *savedErrno = errno;
    }
    return n;
}
// Buffer.cpp 末尾添加

Buffer& Buffer::operator<<(const std::string& str) {
    if (!str.empty()) {
        append(str.data(), str.size());
    }
    return *this;
}

Buffer& Buffer::operator<<(const char* str) {
    if (str) {
        append(str, strlen(str));
    }
    return *this;
}