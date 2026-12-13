#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "knpsack.hpp"

class DatasetLoader{
    public:
        std::vector<Item> loadItems(const std::string &fileName);
        std::vector<KnapsackInstance> loadInstances(const std::string &fileName);
};