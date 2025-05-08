SRC=$(shell ls *.cc)
OBJ=$(SRC:.cc=.o)
BIN=mycode

$(BIN):$(OBJ)
	g++ -o $@ $^ -std=c++11 #-g
%.o:%.cc
	g++ -c $< -std=c++11 #-g

.PHONY:
clean:
	rm -f $(OBJ) $(BIN)
