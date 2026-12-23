CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -g
LDLIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRCS := $(wildcard *.cpp) $(wildcard engine/*.cpp) $(wildcard engine/pieces/*.cpp) $(wildcard players/*.cpp) $(wildcard view/*.cpp)
OBJS := $(SRCS:.cpp=.o)
TARGET := mychess

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
