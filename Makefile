CXX=g++
CXXFLAGS=-std=c++20 -Wall -Wextra -Iinclude

SRC=$(wildcard src/* .cpp)
OBJ=$(SRC:.cpp=.o)

TARGET=chronicle

all: $(TARGET)

$(TARGET):$(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o $(TARGET)