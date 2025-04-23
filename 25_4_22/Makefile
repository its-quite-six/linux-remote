SRC=$(shell ls *.c)
OBJ=$(SRC:.c=.o)
BIN=process

$(BIN):$(SRC)
	gcc -o $@ $^
%.o:%.c
	gcc -c $<

.PHONY:
clean:
	rm -f $(OBJ) $(BIN)
