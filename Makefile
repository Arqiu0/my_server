all: client epollserver

client: client.cpp client_socket.cpp
	g++ -o client -g client.cpp client_socket.cpp

epollserver: epollserver.cpp Socket.cpp InetAddress.cpp epoll.cpp Channel.cpp
	g++ -o epollserver -g epollserver.cpp Socket.cpp InetAddress.cpp epoll.cpp Channel.cpp

clean:
	rm -f client epollserver