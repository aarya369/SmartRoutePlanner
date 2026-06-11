CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2

TARGET := route_planner

SOURCES := \
	src/main.cpp \
	src/Graph.cpp \
	src/GraphLoader.cpp \
	src/RoutePlanner.cpp \
	src/TrafficPredictor.cpp \
	src/JsonExporter.cpp

HEADERS := \
	src/Graph.h \
	src/GraphLoader.h \
	src/TrafficPredictor.h \
	src/JsonExporter.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)