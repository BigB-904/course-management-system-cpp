# make         build the program
# make run     build and run it from the project folder (it reads data/)
# make clean   remove build output and generated logs

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2

TARGET  := cms
SOURCES := $(wildcard src/*.cpp)
HEADERS := $(wildcard src/*.h)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
	rm -rf data/output
