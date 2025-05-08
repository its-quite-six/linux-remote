SRC=$(shell ls *.cc)
OBJ=$(SRC:.cc=.o)
BIN=mycode

$(BIN):$(OBJ)
	g++ -o $@ $^
%.o:%.cc
	g++ -c $<

.PHONY:
clean:
	rm -f $(OBJ) $(BIN)
