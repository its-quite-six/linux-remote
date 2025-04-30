SRC=$(shell ls *.c)
OBJ=$(SRC:.c=.o)
BIN=mycode

$(BIN):$(OBJ)
	gcc -o $@ $^
%.o:%.c
	gcc -c $<

.PHONY:
clean:
	rm -f $(BIN) $(OBJ)
