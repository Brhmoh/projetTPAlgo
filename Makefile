CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I. -Iinclude
.DEFAULT_GOAL := help

BUILD_DIR = build
BENCHMARK_SOURCES = src/Benchmark.cpp src/DatasetLoader.cpp

ALGORITHM_BINS = \
	$(BUILD_DIR)/iterative \
	$(BUILD_DIR)/Recursive \
	$(BUILD_DIR)/IterativeDFS \
	$(BUILD_DIR)/RecursiveDFS \
	$(BUILD_DIR)/Strategy1 \
	$(BUILD_DIR)/Strategy2 \
	$(BUILD_DIR)/Strategy3

.PHONY: help all dynamic exhaustive fractional iterative Recursive IterativeDFS RecursiveDFS Strategy1 Strategy2 Strategy3 clean

help:
	@echo "Run one algorithm benchmark with:"
	@echo "  make iterative | Recursive | IterativeDFS | RecursiveDFS | Strategy1 | Strategy2 | Strategy3"

all: $(ALGORITHM_BINS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/iterative: knapsack/dynamic/iterative.cpp $(BENCHMARK_SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/Recursive: knapsack/dynamic/Recursive.cpp $(BENCHMARK_SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/IterativeDFS: knapsack/Exhaustive/IterativeDFS.cpp $(BENCHMARK_SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/RecursiveDFS: knapsack/Exhaustive/RecursiveDFS.cpp $(BENCHMARK_SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/Strategy1: FractionalKnapsack/Strategy1.cpp $(BENCHMARK_SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/Strategy2: FractionalKnapsack/Strategy2.cpp $(BENCHMARK_SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/Strategy3: FractionalKnapsack/Strategy3.cpp $(BENCHMARK_SOURCES) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

iterative: $(BUILD_DIR)/iterative
	./$(BUILD_DIR)/iterative

Recursive: $(BUILD_DIR)/Recursive
	./$(BUILD_DIR)/Recursive

IterativeDFS: $(BUILD_DIR)/IterativeDFS
	./$(BUILD_DIR)/IterativeDFS

RecursiveDFS: $(BUILD_DIR)/RecursiveDFS
	./$(BUILD_DIR)/RecursiveDFS

Strategy1: $(BUILD_DIR)/Strategy1
	./$(BUILD_DIR)/Strategy1

Strategy2: $(BUILD_DIR)/Strategy2
	./$(BUILD_DIR)/Strategy2

Strategy3: $(BUILD_DIR)/Strategy3
	./$(BUILD_DIR)/Strategy3

dynamic: $(BUILD_DIR)/iterative $(BUILD_DIR)/Recursive
exhaustive: $(BUILD_DIR)/IterativeDFS $(BUILD_DIR)/RecursiveDFS
fractional: $(BUILD_DIR)/Strategy1 $(BUILD_DIR)/Strategy2 $(BUILD_DIR)/Strategy3

clean:
	rm -f $(ALGORITHM_BINS)
