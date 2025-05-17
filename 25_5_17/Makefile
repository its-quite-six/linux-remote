SRC=$(shell ls *.c)
BIN=mycode

$(BIN):$(SRC)
	gcc -o $@ $^ -g

.PHONY:clean
clean:
	rm -f $(BIN) *.txt
