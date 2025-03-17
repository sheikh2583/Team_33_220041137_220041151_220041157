# Makefile for MySFMLProject

# Compiler and Linker
CXX = clang++ -std=c++20

# Compiler flags
CXXFLAGS = -Iinclude -I/opt/homebrew/opt/sfml@2/include

# Linker flags
LDFLAGS = -L/opt/homebrew/opt/sfml@2/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

# Source and object files
SRCDIR = src
INCDIR = include
SRCS = $(wildcard $(SRCDIR)/*.cpp) main.cpp
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = main

# Default target
all: $(TARGET)

# Rule to link object files to create the executable
$(TARGET): $(OBJS)
	$(CXX) -o $@ $^ $(LDFLAGS)

# Rule to compile source files into object files
%.o: %.cpp
	$(CXX) -c $< -o $@ $(CXXFLAGS)

# Run target: compiles (if necessary) and then runs the program
run: $(TARGET)
	./$(TARGET)

# Clean rule to remove generated files
clean:
	rm -f $(OBJS) $(TARGET)

# Phony targets
.PHONY: all clean run
