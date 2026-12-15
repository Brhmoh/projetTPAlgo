#include "knpsack.hpp"
#include "include/Benchmark.hpp"
#include <vector>
#include <algorithm>

void sortByRatio(std::vector<Item>& items) {
    int n = items.size();

    std::vector<Item> temp(n);

    for (int size = 1; size < n; size *= 2) {
        for (int left = 0; left < n; left += 2 * size) {

            int mid = std::min(left + size, n);
            int right = std::min(left + 2 * size, n);

            int i = left;
            int j = mid;
            int k = left;

            while (i < mid && j < right) {
                double ratio1 = items[i].value / items[i].weight;
                double ratio2 = items[j].value / items[j].weight;

                if (ratio1 >= ratio2) {
                    temp[k++] = items[i++];
                } else {
                    temp[k++] = items[j++];
                }
            }

            while (i < mid) {
                temp[k++] = items[i++];
            }

            while (j < right) {
                temp[k++] = items[j++];
            }

            for (int p = left; p < right; p++) {
                items[p] = temp[p];
            }
        }
    }
}

KnapsackResult Strategy3(KnapsackInstance instance) {

    sortByRatio(instance.items);
    double weight = instance.capacity;
    double value = 0.0;

    std::vector<Item> selectedItems;

    for(std::size_t i = 0; i < instance.items.size(); i++) {
        if(weight <= 1e-9) {
            break;
        }
        if(instance.items[i].weight <= weight) {
            weight -= instance.items[i].weight;
            value += instance.items[i].value;
            selectedItems.push_back(instance.items[i]);
        }
        else {
            instance.items[i].fraction = weight / instance.items[i].weight;
            weight -= instance.items[i].fraction * instance.items[i].weight;
            value += instance.items[i].fraction * instance.items[i].value;
            selectedItems.push_back(instance.items[i]);
        }
    }

    KnapsackResult result;
    result.selectedItems = selectedItems;
    result.totalValue = value;
    result.totalWeight = instance.capacity - weight;

    return result;
}

int main() {
    Benchmark benchmark(Strategy3);
    benchmark.executeBenchmark("Strategy3");
}
