
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

TARGET = MazeRunner.exe
SOURCES = main.cpp enemy.cpp maze.cpp player.cpp AI.cpp
HEADERS = enemy.h maze.h player.h AI.h

.PHONY: all

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -x c++ $(SOURCES) -o $(TARGET)
