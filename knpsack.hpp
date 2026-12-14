#pragma once
#include <vector>
#include <iostream>
#include <string>

struct Item {
    std::string id;
    double weight;
    double value;
    double fraction = 1.0;
};

struct KnapsackInstance {
    std::vector<Item> items; 
    std::string id;
    std::string type;  
    double capacity;
    int replicate;
};

struct KnapsackResult {
    double totalValue;
    double totalWeight;
    std::vector<Item> selectedItems;
};