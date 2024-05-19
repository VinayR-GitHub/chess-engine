CC=g++
CFLAGS=-Wall -Ofast
BUILD=build
COMPONENTS=$(BUILD)/helper.o $(BUILD)/board.o $(BUILD)/fen.o $(BUILD)/movegen.o $(BUILD)/gameend.o $(BUILD)/eval.o $(BUILD)/heuristic.o $(BUILD)/search.o

all: fish

fish: main.cpp $(COMPONENTS)
	$(CC) $< $(BUILD)/*.o -o $@

$(BUILD)/%.o: %.cpp $(BUILD)
	$(CC) -c $(CFLAGS) $< -o $@

.PHONY: build clean
clean:
	-rm edit $(COMPONENTS)