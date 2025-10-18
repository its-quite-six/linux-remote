.PHONY:all
all: parser debug http_server

parser:Parser.cc
	g++ -o $@ $^ -std=c++17 -lboost_system -lboost_filesystem
debug:Debug.cc
	g++ -o $@ $^ -std=c++17 -ljsoncpp
http_server:http_server.cc
	g++ -o $@ $^ -std=c++17 -ljsoncpp
.PHONY:clean
clean:
	rm -f debug http_server
