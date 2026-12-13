#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "knpsack.hpp"

class DatasetLoader{
    public:
        std::vector<Item> loadItems(int n, std::string instanceId);
        std::vector<KnapsackInstance> loadInstances(const int n);
    private:
        static std::string buildPath(int n, const std::string& prefix);
};