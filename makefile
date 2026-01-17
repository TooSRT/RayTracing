CXX      = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O3 -fopenmp -Iinclude
TARGET   = image
SRC      = $(wildcard src/*.cpp)
OBJ      = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(TARGET)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) src/*.o *.ppm

.PHONY: all clean

run: $(TARGET)
	./$(TARGET)
	mv output.ppm images/
