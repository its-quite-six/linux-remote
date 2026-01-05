.PHONY:all
all: common list set hash zset

zset:zset.cc
	g++ -o $@ $^ -std=c++17 -lhiredis /usr/local/lib/libredis++.so.1 -lpthread

hash:hash.cc
	g++ -o $@ $^ -std=c++17 -lhiredis /usr/local/lib/libredis++.so.1 -lpthread

set:set.cc
	g++ -o $@ $^ -std=c++17 -lhiredis /usr/local/lib/libredis++.so.1 -lpthread

list:list.cc
	g++ -o $@ $^ -std=c++17 -lhiredis /usr/local/lib/libredis++.so.1 -lpthread

common:common.cc
	g++ -o $@ $^ -std=c++17 -lhiredis /usr/local/lib/libredis++.so.1 -lpthread

.PHONY:clean
clean:
	rm -f common
	rm -f list
	rm -f set
	rm -f hash
	rm -f zset