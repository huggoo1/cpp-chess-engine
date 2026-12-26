CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -O3 -march=native
LDLIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRCS := $(wildcard *.cpp) $(wildcard engine/*.cpp) $(wildcard engine/pieces/*.cpp) $(wildcard players/*.cpp) $(wildcard view/*.cpp)
OBJS := $(SRCS:.cpp=.o)
TARGET := mychess

# Ajusta esta ruta a donde tengas raylib/src (con su libraylib.web.a web)
RAYLIB_WEB_DIR := ../raylib/src
WEB_OUT := web_build/index.html

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

web:
	mkdir -p web_build
	em++ -std=c++20 -O3 -DPLATFORM_WEB \
		$(SRCS) \
		-I$(RAYLIB_WEB_DIR) \
		$(RAYLIB_WEB_DIR)/libraylib.web.a \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s ALLOW_MEMORY_GROWTH=1 \
		--preload-file assets \
		-o $(WEB_OUT)

clean:
	rm -f $(OBJS) $(TARGET)

clean-web:
	rm -rf web_build

.PHONY: all run web clean clean-web
