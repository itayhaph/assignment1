# Directories
SRC_DIR = src
INCLUDE_DIR = include
BIN_DIR = bin

# Automatically detect all source files in the src directory
SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)

# Generate object files in the bin directory
OBJ_FILES = $(patsubst $(SRC_DIR)/%.cpp, $(BIN_DIR)/%.o, $(SRC_FILES))

# Name of the executable
TARGET = $(BIN_DIR)/simulation

# Default rule: clean, compile, and run
all: clean $(TARGET)

# Rule to build the final executable
$(TARGET): $(OBJ_FILES)
	@mkdir -p $(BIN_DIR)
	g++ -g -Wall -Weffc++ -std=c++11 -Iinclude -o $@ $^

# Rule to compile all .cpp files into .o files
$(BIN_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BIN_DIR)
	g++ -g -Wall -Weffc++ -std=c++11 -Iinclude -c $< -o $@

# Clean rule: remove all compiled files and the executable
clean:
	rm -rf $(BIN_DIR)