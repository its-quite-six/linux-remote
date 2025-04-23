SRC=$(shell ls *.c)
OBJ=$(SRC:.c=.o)
BIN=mycode

$(BIN):$(OBJ)
	gcc -o $@ $^ -g -std=c99
%.o:%.c
	gcc -c $< -g -std=c99

.PHONY:
clean:
	rm -f $(BIN) $(OBJ)
