SRC=$(shell ls *.c)
OBJ=$(SRC:.c=.o)
BIN=mycode

$(BIN):$(OBJ)
	gcc -o $@ $^ -std=c99
%.o:%.c
	gcc -c $< -std=c99

.PHONY:
clean:
	rm -f $(OBJ) $(BIN)
