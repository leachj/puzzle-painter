CXX = clang++
CXXFLAGS = -std=c++11 -Wall -Wno-deprecated-declarations -DGL_SILENCE_DEPRECATION

# Include paths
CPPFLAGS = -I. -Iinclude \
           $(shell sdl2-config --cflags)

# Linker flags
LDFLAGS = $(shell sdl2-config --libs) \
          -lSDL2_image -lSDL2_mixer \
          -framework OpenGL

SRCS = Block.cpp BlockFactory.cpp Ball.cpp Coin.cpp Door.cpp Enemy.cpp \
       Goal.cpp MD3Loader.cpp OneWay.cpp Painter.cpp SoundPlayer.cpp \
       Textures.cpp Wall.cpp framework.cpp

OBJS = $(SRCS:.cpp=.o)
TARGET = PuzzlePainter

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
