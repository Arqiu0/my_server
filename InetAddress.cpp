#include "InetAddress.h"


InetAddress::InetAddress(const std::string ip, uint16_t port){
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip.c_str());
}

InetAddress::InetAddress() {
    
}

// InetAddress::InetAddress(const sockaddr_in client_addr):addr(client_addr){}

InetAddress::~InetAddress() = default;

const char* InetAddress::IP(){
    return inet_ntoa(addr.sin_addr);
}

uint16_t InetAddress::port(){
    return ntohs(addr.sin_port);
}

sockaddr* InetAddress::getSockaddr(){
    return (sockaddr*)&addr;
}

void InetAddress::setaddr(const sockaddr_in client_addr){
    addr = client_addr;
}