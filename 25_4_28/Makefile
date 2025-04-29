SRC=$(shell ls *.c)
OBJ=$(SRC:.c=.o)
BIN=mycode

$(BIN):$(OBJ)
	g++ -o $@ $^
%.o:%.c
	g++ -c $<

.PHONY:
clean:
	rm -f $(BIN) $(OBJ)
