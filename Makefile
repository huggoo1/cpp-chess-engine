CXX      := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -O3 -march=native
LDLIBS   := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Directorios
BUILD_DIR  := build/desktop
UCI_DIR    := build/uci
WEB_DIR    := docs
TARGET     := $(BUILD_DIR)/mychess
UCI_TARGET := $(UCI_DIR)/mychess_uci

# Fuentes (incluye tus subcarpetas)
SRCS := $(filter-out main_uci.cpp,$(wildcard *.cpp)) \
        $(wildcard engine/*.cpp) \
        $(wildcard engine/pieces/*.cpp) \
        $(wildcard players/*.cpp) \
        $(wildcard view/*.cpp)

UCI_SRCS := main_uci.cpp \
            $(wildcard engine/*.cpp) \
            $(wildcard engine/pieces/*.cpp) \
            $(wildcard players/*.cpp)

# Los .o y .d se generan dentro de build/desktop y build/uci respetando la estructura de carpetas
OBJS     := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS     := $(OBJS:.o=.d)
UCI_OBJS := $(patsubst %.cpp,$(UCI_DIR)/%.o,$(UCI_SRCS))
UCI_DEPS := $(UCI_OBJS:.o=.d)

# Configuración Web (Emscripten / GitHub Pages)
EMXX           := em++
RAYLIB_WEB_DIR := ../raylib/src
WEB_OUT        := $(WEB_DIR)/index.html
WEB_FLAGS      := -std=c++20 -O3 -DPLATFORM_WEB \
                  -I$(RAYLIB_WEB_DIR) \
                  -s USE_GLFW=3 \
                  -s ASYNCIFY \
                  -s ALLOW_MEMORY_GROWTH=1 \
                  -s INITIAL_MEMORY=67108864 \
                  --preload-file assets

.PHONY: all run uci web clean clean-web clean-all

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDLIBS)

# Compila cada .cpp en build/desktop/.../*.o y genera dependencias (.d)
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

# Compilación del motor UCI (sin main.cpp, view/ ni Raylib)
uci: $(UCI_TARGET)

$(UCI_TARGET): $(UCI_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(UCI_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Compilación para GitHub Pages (salida en docs/)
web:
	@mkdir -p $(WEB_DIR)
	$(EMXX) $(WEB_FLAGS) $(SRCS) $(RAYLIB_WEB_DIR)/libraylib.web.a -o $(WEB_OUT)

clean:
	rm -rf build

clean-web:
	rm -rf $(WEB_DIR)

clean-all: clean clean-web

# Incluye las dependencias de los .h para recompilar solo lo necesario
-include $(DEPS) $(UCI_DEPS)
