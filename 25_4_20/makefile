#SRC=${shell ls *.c}
SRC=${wildcard *.c}
OBJ=${SRC:.c=.o} 
BIN=mycode

$(BIN):$(OBJ)
	@gcc -o $@ $^
	@echo "linking ... $^ to $@"
%.o:%.c
	@gcc -c $<
	@echo "compling ... $< to $@"
.PHONY:
clean:
	@rm -rf $(BIN) $(OBJ)
	@echo "delete $(BIN) $(OBJ)"
.PHONY:
PRINT:
	@echo ${SRC}
	@echo ${OBJ}
