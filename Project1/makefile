CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

# Target executable
TARGET = linked_calc

# Source files
SRC = linked_calc.cpp tester.cpp

# Object files
OBJ = $(SRC:.cpp=.o)

# Default rule
all: $(TARGET)

# Linking the final executable
$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

# Compiling source files into object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up compiled files
clean:
	rm -f $(OBJ) $(TARGET)

# Run tests
run: $(TARGET)
	./$(TARGET)