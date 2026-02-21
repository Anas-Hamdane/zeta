CXX        := clang++
CXXFLAGS   := -g -std=c++17 -Wall -Wextra -lfmt -lgit2

SRC        := src
BUILD      := build
TARGET     := $(BUILD)/zeta

SOURCES := $(SRC)/main.cpp \
					 $(SRC)/utils.cpp
OBJECTS := $(SOURCES:$(SRC)/%.cpp=$(BUILD)/%.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(CXXFLAGS)

$(BUILD)/%.o: $(SRC)/%.cpp | $(BUILD)
	@mkdir -p $(dir $@)
	$(CXX) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)
