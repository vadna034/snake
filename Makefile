# Compiler
CXX = g++

# Compiler and linker flags
CXXFLAGS = -Wall -g
LDLIBS = -lncurses

# Target
TARGET = snake

# Sources and objects
SRCS = snake.cpp
OBJS = $(SRCS:.cpp=.o)

# Default target
all: $(TARGET)

# Linking
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LDLIBS)

# Compilation
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@ $(LDLIBS)

# Clean
clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean

