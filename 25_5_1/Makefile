SRC=$(shell ls *.cpp)
OBJ=$(SRC:.c=.o)
BIN=mycode

$(BIN):$(OBJ)
	g++ -o $@ $^ 
%.o:%.c
	g++ -c $<

.PHONT:
clean:
	rm -f $(OBJ) $(BIN)
