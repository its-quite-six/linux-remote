SRC=$(shell ls *.cc)
BIN=mycode

$(BIN):$(SRC)
	g++ -o $@ $^

.PHONY:clean
clean:
	rm -rf $(SRC) $(BIN)