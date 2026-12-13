#include <vector>
#include <iostream>
#include <string>

struct Item {
    std::string id;
    double weight;
    double value;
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

struct KnapsackResult {
    double totalValue;
    double totalWeight;
    std::vector<std::string> selectedItems;
};


struct SelectedItem {
    int id;
    double fraction;
};

struct FractionalKnapsackResult {
    double totalValue;
    double totalWeight;
    std::vector<SelectedItem> selectedItems;
};