# Reactor Chat Server

一个基于 **Reactor 模型** 的轻量级高并发聊天服务器，使用纯 C++17 实现，不依赖任何第三方库。

### 项目特点

- 使用 **epoll ET 模式** + **Reactor 模式** 实现高并发事件驱动
- 自定义应用层协议（定长包头 + 包体），彻底解决 TCP 粘包/半包问题
- I/O 线程与业务逻辑线程池解耦，提升系统吞吐量
- 支持多客户端实时群聊、消息广播
- 支持公网部署（已在阿里云 Ubuntu 测试通过）
- 代码结构清晰，模块化设计（Socket、Epoll、Channel、Buffer、TcpConnection、ChatServer）

### 技术栈

- C++17
- Linux 系统编程（epoll、socket、多线程）
- Reactor 模型
- 线程池
- CMake / Makefile 构建
- TCP 长连接 + 心跳检测（待完善）

编译命令：g++ -std=c++17 -O2 -I. *.cpp -o server -lpthread
启动http服务器：./server

### 项目结构
