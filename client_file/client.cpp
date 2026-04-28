#include "client_socket.cpp"
#include <cstdlib>
int main(int argc, char* argv[]){
    ClientSocket client=ClientSocket();
    client.connect_to_server("127.0.0.1",8080);
    client.sendFile("test.txt", 20);
    return 0;
}