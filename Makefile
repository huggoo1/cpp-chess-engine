CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g

SRCS := $(wildcard *.cpp) $(wildcard engine/*.cpp) $(wildcard engine/pieces/*.cpp) $(wildcard engine/players/*.cpp) $(wildcard view/*.cpp)
OBJS := $(SRCS:.cpp=.o)
TARGET := mychess

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
