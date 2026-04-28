#include "server_socket.cpp"
#include <signal.h>

int main() {
    ServerSocket server= ServerSocket();
    server.bind_and_listen(8080);
    char buffer[1024];
    // pid_t pid = signal(SIGCHLD, SIG_IGN);
    while (true) {
        server.receiveFile();
    }
    return 0;

}