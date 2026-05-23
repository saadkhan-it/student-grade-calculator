# Simple Makefile for the Student Grade Calculator.
# Works with g++ / MinGW on Windows and with g++/clang++ on Linux & macOS.

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET   := grade_calculator
SRCS     := main.cpp Student.cpp GradeCalculator.cpp
OBJS     := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all clean
