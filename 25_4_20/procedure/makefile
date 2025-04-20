#SRC=${shell ls *.c}
SRC=${wildcard *.c}
OBJ=${SRC:.c=.o} 
BIN=mycode

$(BIN):$(OBJ)
	@gcc -o $@ $^ -std=c99
	@echo "linking ... $^ to $@"
%.o:%.c
	@gcc -c $< -std=c99
	@echo "compling ... $< to $@"
.PHONY:
clean:
	@rm -f $(BIN) $(OBJ)
	@echo "delete $(BIN) $(OBJ)"
.PHONY:
PRINT:
	@echo ${SRC}
	@echo ${OBJ}
