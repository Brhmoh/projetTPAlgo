CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I.

DYNAMIC_ITERATIVE = knapsack/dynamic/iterative.cpp
DYNAMIC_RECURSIVE = knapsack/dynamic/Recursive.cpp

EXHAUSTIVE_ITERATIVE = knapsack/Exhaustive/IterativeDFS.cpp
EXHAUSTIVE_RECURSIVE = knapsack/Exhaustive/RecursiveDFS.cpp

FRACTIONAL_STRATEGY1 = FractionalKnapsack/Strategy1.cpp
FRACTIONAL_STRATEGY2 = FractionalKnapsack/Strategy2.cpp
FRACTIONAL_STRATEGY3 = FractionalKnapsack/Strategy3.cpp

DYNAMIC_MAIN = knapsack/dynamic/main.cpp
EXHAUSTIVE_MAIN = knapsack/Exhaustive/main.cpp
FRACTIONAL_MAIN = FractionalKnapsack/main.cpp
KNAPSACK_MAIN = knapsack/main.cpp

BUILD_DIR = build

DYNAMIC = dynamic_knapsack
EXHAUSTIVE = exhaustive_knapsack
FRACTIONAL = fractional_knapsack
KNAPSACK = knapsack

DYNAMIC_BUILD = $(BUILD_DIR)/$(DYNAMIC)
EXHAUSTIVE_BUILD = $(BUILD_DIR)/$(EXHAUSTIVE)
FRACTIONAL_BUILD = $(BUILD_DIR)/$(FRACTIONAL)
KNAPSACK_BUILD = $(BUILD_DIR)/$(KNAPSACK)

.PHONY: all dynamic exhaustive knapsack fractional clean

all: dynamic exhaustive knapsack fractional

dynamic:
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(DYNAMIC_MAIN) \
	$(DYNAMIC_RECURSIVE) $(DYNAMIC_ITERATIVE) \
	-o $(DYNAMIC_BUILD)

exhaustive:
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(EXHAUSTIVE_MAIN) \
	$(EXHAUSTIVE_ITERATIVE) $(EXHAUSTIVE_RECURSIVE) \
	-o $(EXHAUSTIVE_BUILD)

fractional:
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(FRACTIONAL_MAIN) \
	$(FRACTIONAL_STRATEGY1) \
	$(FRACTIONAL_STRATEGY2) \
	$(FRACTIONAL_STRATEGY3) \
	-o $(FRACTIONAL_BUILD)

knapsack:
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(KNAPSACK_MAIN) -o $(KNAPSACK_BUILD)

clean:
	rm -rf $(BUILD_DIR)

