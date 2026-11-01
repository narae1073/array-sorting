# array-sorting — build and test
#
#   make        # build ./main (same binary the VS Code task produces)
#   make run    # build and run
#   make test   # build and run the correctness tests (UBSan enabled)
#   make clean  # remove objects, binary and build/

CXX      ?= g++
CXXFLAGS ?= -O2 -std=c++17 -Wall -Wextra -Wpedantic
CPPFLAGS += -I.
LDFLAGS  ?=
DEPFLAGS := -MMD -MP

BUILD  := build
TARGET := main

SRCS := main.cpp sortingFunctions.cpp arrayUtils.cpp
OBJS := $(SRCS:%.cpp=$(BUILD)/%.o)
DEPS := $(OBJS:.o=.d)

TEST_SRCS := tests/test_sorts.cpp sortingFunctions.cpp arrayUtils.cpp
TEST_BIN  := $(BUILD)/test_sorts

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD)/%.o: %.cpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(TEST_BIN): $(TEST_SRCS) sortingFunctions.h arrayUtils.h | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -g -fsanitize=undefined -fno-sanitize-recover=all $(TEST_SRCS) -o $@

$(BUILD):
	mkdir -p $(BUILD)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)
	rm -rf $(BUILD)

-include $(DEPS)
