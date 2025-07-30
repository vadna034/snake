# Compiler
CXX = g++

# Compiler and linker flags
CXXFLAGS = -Wall -g

# Target
TARGET = snake

# Sources and objects
SRCS = snake.cpp
OBJS = $(SRCS:.cpp=.o)

# Default target
all: $(TARGET)

# Linking
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compilation
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean

