CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g -Iengine -Iview

SRCS := $(wildcard *.cpp engine/*.cpp view/*.cpp)
OBJS := $(SRCS:.cpp=.o)
TARGET := mychess

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
