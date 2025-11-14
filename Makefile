CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic

TARGET := main
SRC := main.cpp

all: $(TARGET)

$(TARGET): $(SRC) Matrix.h
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

