# Makefile for Smart Parking Management System

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = parking_system
SOURCES = src/main.cpp
HEADERS = src/parking_system.h src/auth.h
OBJS = $(SOURCES:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)
	@echo "✅ Build successful! Run with: ./$(TARGET)"

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS) *.o parking_data.json
	@echo "✅ Cleaned up build artifacts"

# Rebuild everything
rebuild: clean all
