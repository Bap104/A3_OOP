CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -Iinclude
SRCS := $(wildcard src/*.cpp)

ifeq ($(OS),Windows_NT)
	TARGET := main.exe
	CLEAN_CMD = cmd /c "if exist $(TARGET) del /Q $(TARGET)"
else
	TARGET := main
	CLEAN_CMD = rm -f $(TARGET) *.o src/*.o
endif

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	$(CLEAN_CMD)

.PHONY: all clean
