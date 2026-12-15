#include <iostream>
#include "../include/DatasetLoader.hpp"
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>
#include "knpsack.hpp"

std::string DatasetLoader::buildPath(int n, const std::string& prefix) {
    std::ostringstream path;

    path << "knapsack_dataset_students/knapsack_n"
         << std::setfill('0') << std::setw(4) << n
         << "/" << prefix
         << std::setfill('0') << std::setw(4) << n
         << ".csv";

    return path.str();
}

std::vector<Item> DatasetLoader::loadItems(int n, std::string instanceId) {
    std::string fullPath = buildPath(n, "items_n");

    std::vector<Item> items;
    std::ifstream file(fullPath);

    if(!file.is_open()) {
        std::ostringstream message;
        message << "The file with path " << fullPath << " could not be opened.";
        throw std::runtime_error(message.str());
    }

    std::string line;

    std::getline(file, line);

    while(std::getline(file, line) && n > 0) {
        Item item;
        std::stringstream ss(line);

        std::string instance_id;
        std::string item_index;
        std::string weight;
        std::string profit;

        std::getline(ss, instance_id, ',');
        std::getline(ss, item_index, ',');
        std::getline(ss, weight, ',');
        std::getline(ss, profit, ',');

        if(instance_id == instanceId) {
            int w = std::stoi(weight);
            int p = std::stoi(profit);

            item.id = item_index;
            item.weight = w;
            item.value = p;

            items.push_back(item);
            n--;
        }
    }
    return items;
}

std::vector<KnapsackInstance> DatasetLoader::loadInstances(int n) {
    std::string fullPath = buildPath(n, "instances_n");
    std::vector<KnapsackInstance> instances;

    std::ifstream file(fullPath);

    if(!file.is_open()) {
        std::ostringstream message;
        message << "The file with path " << fullPath << " could not be opened.";
        throw std::runtime_error(message.str());
    }

    std::string line;

    std::getline(file, line);

    while(std::getline(file, line)){
        KnapsackInstance instance; 
        std::vector<Item> items;

        std::stringstream ss(line);

        std::string id;
        std::string type;
        std::string numberItems;
        std::string replicate;
        std::string capacity;

        std::getline(ss, id, ',');
        std::getline(ss, type, ',');
        std::getline(ss, numberItems, ',');
        std::getline(ss, replicate, ',');
        std::getline(ss, capacity, ',');

       instance.id = id;
       instance.replicate = std::stoi(replicate);
       instance.capacity = std::stod(capacity);
       instance.type = type;

       int n = std::stoi(numberItems);
       items = loadItems(n, id);
       if(n < 0 || items.size() != static_cast<std::size_t>(n)) {
        throw std::runtime_error("array must have " + std::to_string(n) + " items");
       }
       
       instance.items = items;
       instances.push_back(instance);

    }
    if(instances.size() <= 0) {
        throw std::runtime_error("it didnt load any instance");
    }
    return instances;
}

const std::vector<KnapsackInstance>& DatasetLoader::loadAllInstances() {
    allInstances.clear();

    for (const int itemCount : itemCounts) {
        const std::vector<KnapsackInstance> instances = loadInstances(itemCount);
        for (const KnapsackInstance& instance : instances) {
            allInstances.push_back(instance);
        }
    }

    return allInstances;
}