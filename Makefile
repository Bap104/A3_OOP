CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -pedantic -Iinclude

CORE_SRCS := \
	src/Types.cpp \
	src/InputUtils.cpp \
	src/CongThucPhi.cpp \
	src/KhachHang.cpp \
	src/HopDongBaoHiem.cpp \
	src/HopDongFactory.cpp \
	src/YeuCauBoiThuong.cpp \
	src/CongTyBaoHiem.cpp \
	src/MenuHandlers.cpp

CORE_OBJS := $(patsubst src/%.cpp,build/%.o,$(CORE_SRCS))
MAIN_OBJ := build/main.o
TEST_OBJ := build/test_main.o

TARGET := insurance_sim
TEST_TARGET := run_tests

.PHONY: all clean test run

all: $(TARGET)

$(TARGET): $(CORE_OBJS) $(MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST_TARGET): $(CORE_OBJS) $(TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/test_main.o: tests/test_main.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

test: $(TEST_TARGET)
	./$(TEST_TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET) $(TEST_TARGET)
