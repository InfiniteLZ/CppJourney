CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined
TARGET   := app
SRC      := $(wildcard *.cpp)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: run debug clean
