#include <iostream>
#include <Benchmark.hpp>
#include <knpsack.hpp>
#include <functional>
#include <DatasetLoader.hpp>
#include <vector>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

static void ensureDirectory(const std::string& path) {
#ifdef _WIN32
    _mkdir(path.c_str());
#else
    mkdir(path.c_str(), 0755);
#endif
}

Benchmark::Benchmark(const std::function<KnapsackResult(KnapsackInstance)>& algorithm) 
    : algorithm(algorithm) 
{
}

Benchmark::Benchmark(const std::function<KnapsackResult(KnapsackInstance)>& algorithm, int repetition) 
    : algorithm(algorithm), repetition(repetition) 
{
}

void Benchmark::executeBenchmark(std::string algoName) {
    DatasetLoader loader;
    ensureDirectory("result");
    ensureDirectory("result/data");
    ensureDirectory("result/data/" + algoName);
    std::ostringstream itemsPath;
    itemsPath << "result/data/" << algoName << "/items.csv";

    std::ofstream itemsFile(itemsPath.str(), std::ios::app);
    if(!itemsFile.is_open()) {
        std::ostringstream message;
        message << "The file with path " << itemsPath.str() << " could not be opened.";
        throw std::runtime_error(message.str());
    }
    if (itemsFile.tellp() == 0) {
        itemsFile << "InstanceID,ItemID,Value,Weight,Fraction\n";
    }

    std::ostringstream instancePath;
    instancePath << "result/data/" << algoName << "/instance.csv";

    std::ofstream instanceFile(instancePath.str(), std::ios::app);
    if(!instanceFile.is_open()) {
        std::ostringstream message;
        message << "The file with path " << instancePath.str() << " could not be opened.";
        throw std::runtime_error(message.str());
    }
    if (instanceFile.tellp() == 0) {
        instanceFile << "InstanceID,Algorithm,NumberOfItems,Repetition,ExecutionTime_ns,TotalValue,TotalWeight\n";
    }

    int completed = 0;
    int total = 0;
    for(int i : loader.itemCounts) {
        std::vector<KnapsackInstance> instances = loader.loadInstances(i); 
        total += instances.size();
        
        for(const KnapsackInstance& instance : instances) {
            KnapsackResult firstResult;

            for(int j = 0; j < repetition; j++) {
                auto start = std::chrono::high_resolution_clock::now();
                KnapsackResult result = algorithm(instance);
                auto end = std::chrono::high_resolution_clock::now();
                const auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);

                if (j == 0) {
                    firstResult = result;
                }

                instanceFile << instance.id << ',' << algoName << ',' << instance.items.size() << ','
                             << (j + 1) << ',' << duration.count() << ',' << result.totalValue << ','
                             << result.totalWeight << '\n';
            }

            for (const Item& item : firstResult.selectedItems) {
                itemsFile << instance.id << ',' << item.id << ',' << item.value << ','
                          << item.weight << ',' << std::fixed << std::setprecision(6)
                          << item.fraction << '\n';
            }
            completed++;

            std::cout << "[" << completed << "/" << total << "] "
                << algoName
                << " | Instance: " << instance.id
                << " | Items: " << instance.items.size()
                << " | Completed\n";
        }
    }

    std::cout << "\n========== BENCHMARK FINISHED ==========\n";
    std::cout << "Algorithm: " << algoName << '\n';
    std::cout << "Instances processed: " << completed << "/" << total << '\n';
    std::cout << "Total executions: " << completed * repetition << '\n';
    std::cout << "========================================\n";
}