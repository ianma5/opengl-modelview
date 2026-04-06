# Compiler and standard
CXX = g++
CXXFLAGS = -std=c++20 -Wall

# Linker flags for OpenGL, GLFW, and GLEW
LDFLAGS = -lGL -lglfw -lGLEW

# Target executable name
TARGET = opengl

# Source and Object files
SRCS = main.cpp importobj.cpp
OBJS = $(SRCS:.cpp=.o)

# Default rule to build the target
all: $(TARGET)

# Rule to link the final executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

# Rule to compile .cpp files into .o object files
%.o: %.cpp importobj.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule to clean up build files
clean:
	rm -f $(OBJS) $(TARGET)