#pragma once
#include "Buffer.h"
#include <string>
#include <map>

class HttpContext {
public:
    enum HttpRequestParseState {
        kExpectRequestLine,
        kExpectHeaders,
        kExpectBody,
        kGotAll,
    };

    HttpContext() : state_(kExpectRequestLine) {}

    bool parseRequest(Buffer* buf);

    std::string method() const { return method_; }
    std::string path() const { return path_; }
    std::string version() const { return version_; }
    std::string getHeader(const std::string& field) const;

    bool gotAll() const { return state_ == kGotAll; }
    void reset();

private:
    bool processRequestLine(const char* begin, const char* end);

    HttpRequestParseState state_;
    std::string method_;
    std::string path_;
    std::string version_;
    std::map<std::string, std::string> headers_;
};