#include "../../knpsack.hpp"
#include "../../include/Benchmark.hpp"

#include <vector>

static double bestValue = 0.0;
static std::vector<char> bestTaken;
static std::vector<char> currentTaken;

static void dfs(const std::vector<Item>& items,
                int i,
                double remainingW,
                double currentValue) {
    if (i == (int)items.size()) {
        if (currentValue > bestValue) {
            bestValue = currentValue;
            bestTaken = currentTaken;
        }
        return;
    }

    if (items[i].weight <= remainingW) {
        currentTaken[i] = 1;
        dfs(items, i + 1, remainingW - items[i].weight, currentValue + items[i].value);
        currentTaken[i] = 0;
    }

    dfs(items, i + 1, remainingW, currentValue);
}

KnapsackResult RecursiveDFS(KnapsackInstance instance) {
    bestValue = 0.0;
    currentTaken.assign(instance.items.size(), 0);
    bestTaken.assign(instance.items.size(), 0);

    dfs(instance.items, 0, instance.capacity, 0.0);

    KnapsackResult result;
    result.totalValue = bestValue;
    result.totalWeight = 0.0;
    for (std::size_t i = 0; i < instance.items.size(); ++i) {
        if (bestTaken[i]) {
            result.selectedItems.push_back(instance.items[i]);
            result.totalWeight += instance.items[i].weight;
        }
    }
    return result;
}

int main() {
    Benchmark benchmark(RecursiveDFS);
    benchmark.executeBenchmark("RecursiveDFS");
}
