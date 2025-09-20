.PHONY:all
all: tcpserver tcpclient
tcpserver:main.cc
	g++ -o $@ $^ -std=c++17 -ljsoncpp
tcpclient:client.cc
	g++ -o $@ $^ -std=c++17 -ljsoncpp

.PHONY:clean
clean:
	rm -f tcpserver tcpclient