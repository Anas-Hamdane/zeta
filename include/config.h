#pragma once

#include <string>
namespace zeta
{
struct Config
{
  std::string clangFormat;
  std::string gitIgnore;
  std::string makefile;
  std::string mainFile;

  // clang-format off
  Config(const std::string& parent)
  {
    clangFormat = 
      "BasedOnStyle: LLVM\n"
      "IndentWidth: 2\n"
      "BreakBeforeBraces: Allman\n"
      "AllowShortFunctionsOnASingleLine: All\n"
      "AllowShortIfStatementsOnASingleLine: true\n"
      "AllowShortLoopsOnASingleLine: true\n"
      "ColumnLimit: 80";

    gitIgnore = 
      "build\n"
      "garbage\n"
      "\n"
      ".vscode\n"
      ".idea";

    makefile = 
      "CXX        := clang++\n"
      "CXXFLAGS   := -g -std=c++17 -Wall -Wextra\n"
      "\n"
      "SRC        := src\n"
      "BUILD      := build\n"
      "TARGET     := $(BUILD)/" + parent + "\n"
      "\n"
      "SOURCES := $(SRC)/main.cpp\n"
      "OBJECTS := $(SOURCES:$(SRC)/%.cpp=$(BUILD)/%.o)\n"
      "\n"
      ".PHONY: all clean\n"
      "\n"
      "all: $(TARGET)\n"
      "\n"
      "$(TARGET): $(OBJECTS)\n"
      "	$(CXX) $(OBJECTS) -o $(TARGET) $(CXXFLAGS)\n"
      "\n"
      "$(BUILD)/%.o: $(SRC)/%.cpp | $(BUILD)\n"
      "	@mkdir -p $(dir $@)\n"
      "	$(CXX) -c $< -o $@ $(CXXFLAGS)\n"
      "\n"
      "$(BUILD):\n"
      "	mkdir -p $(BUILD)\n"
      "\n"
      "clean:\n"
      "	rm -rf $(BUILD)";

    mainFile = 
      "#include <iostream>\n"
      "\n"
      "int main(int argc, char *argv[])\n"
      "{\n"
      "  std::cout << \"Hello, World!\" << std::endl;\n"
      "  return 0;\n"
      "}";
  }
  // clang-format on
};
} // namespace zeta
