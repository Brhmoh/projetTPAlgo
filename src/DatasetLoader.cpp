#include <iostream>
#include "../include/DatasetLoader.hpp"
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <unordered_map>
#include "knpsack.hpp"

namespace {

bool fileExists(const std::string& path) {
    std::ifstream file(path);
    return file.is_open();
}

std::string makePath(const std::string& root, int n, const std::string& prefix) {
    std::ostringstream path;
    path << root << "/knapsack_n"
         << std::setfill('0') << std::setw(4) << n
         << "/" << prefix
         << std::setfill('0') << std::setw(4) << n
         << ".csv";
    return path.str();
}

void splitFields(const std::string& line,
                 std::vector<std::string>& fields,
                 std::size_t count) {
    fields.clear();
    std::size_t start = 0;
    while (fields.size() + 1 < count) {
        std::size_t pos = line.find(',', start);
        if (pos == std::string::npos) {
            fields.push_back(line.substr(start));
            start = line.size();
            break;
        }
        fields.push_back(line.substr(start, pos - start));
        start = pos + 1;
    }
    fields.push_back(line.substr(start));
}

Item parseItem(const std::vector<std::string>& fields) {
    Item item;
    item.id = fields[1];
    item.weight = std::stod(fields[2]);
    item.value = std::stod(fields[3]);
    return item;
}

} // namespace

std::string DatasetLoader::buildPath(int n, const std::string& prefix) {
    const std::vector<std::string> roots = {
        "knapsack_dataset_students",
        "../data set",
        "data set"
    };
    for (const std::string& root : roots) {
        std::string candidate = makePath(root, n, prefix);
        if (fileExists(candidate)) {
            return candidate;
        }
    }
    return makePath(roots[0], n, prefix);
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

    std::vector<std::string> fields;
    while(std::getline(file, line) && n > 0) {
        splitFields(line, fields, 4);
        if (fields.size() < 4) {
            continue;
        }
        if(fields[0] == instanceId) {
            items.push_back(parseItem(fields));
            n--;
        }
    }
    return items;
}

std::vector<KnapsackInstance> DatasetLoader::loadInstances(int n) {
    std::string itemsPath = buildPath(n, "items_n");
    std::string instancesPath = buildPath(n, "instances_n");
    std::vector<KnapsackInstance> instances;

    std::ifstream itemsFile(itemsPath);
    if (!itemsFile.is_open()) {
        std::ostringstream message;
        message << "The file with path " << itemsPath << " could not be opened.";
        throw std::runtime_error(message.str());
    }

    std::unordered_map<std::string, std::vector<Item>> itemsByInstance;
    itemsByInstance.reserve(1024);

    std::string line;
    std::getline(itemsFile, line); // header

    std::vector<std::string> fields;
    while (std::getline(itemsFile, line)) {
        if (line.empty()) {
            continue;
        }
        splitFields(line, fields, 4);
        if (fields.size() < 4) {
            continue;
        }
        itemsByInstance[fields[0]].push_back(parseItem(fields));
    }

    std::ifstream file(instancesPath);
    if(!file.is_open()) {
        std::ostringstream message;
        message << "The file with path " << instancesPath << " could not be opened.";
        throw std::runtime_error(message.str());
    }

    std::getline(file, line); // header

    while(std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        splitFields(line, fields, 5);
        if (fields.size() < 5) {
            continue;
        }

        KnapsackInstance instance;
        instance.id = fields[0];
        instance.type = fields[1];
        int numberItems = std::stoi(fields[2]);
        instance.replicate = std::stoi(fields[3]);
        instance.capacity = std::stod(fields[4]);

        auto it = itemsByInstance.find(instance.id);
        if (it != itemsByInstance.end()) {
            instance.items = std::move(it->second);
        }
        if(numberItems < 0 || instance.items.size() != static_cast<std::size_t>(numberItems)) {
            throw std::runtime_error("array must have " + std::to_string(numberItems) + " items");
        }

        instances.push_back(std::move(instance));
    }
    if(instances.empty()) {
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
