# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

# Target and Sources
TARGET = avl_database
SRCS = AVL_Database.cpp db_driver.cpp
OBJS = $(SRCS:.cpp=.o)

# Build target
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up build files
clean:
	rm -f $(OBJS) $(TARGET)