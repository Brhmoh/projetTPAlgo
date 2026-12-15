#include <cstddef>
#include "knpsack.hpp"
#include "include/Benchmark.hpp"
#include <stack>

struct State {
    int index;
    double currentWeight;
    double currentValue;
    std::vector<Item> selectedItems;
};

KnapsackResult IterativeDFS(KnapsackInstance instance) {

    std::stack<State> st;

    // Initial state
    st.push({0, 0.0, 0.0, {}});

    // Best solution found so far
    KnapsackResult bestResult{0.0, 0.0, {}};

    // Explore the decision tree
    while (!st.empty()) {

        State current = st.top();
        st.pop();

        // Check whether all items have been considered
        if (static_cast<std::size_t>(current.index) == instance.items.size()) {

            if (current.currentValue > bestResult.totalValue) {
                bestResult.totalValue = current.currentValue;
                bestResult.totalWeight = current.currentWeight;
                bestResult.selectedItems = current.selectedItems;
            }

            continue;
        }

        // Exclude the current item
        State exclude = current;
        exclude.index++;

        st.push(exclude);

        // Include the current item
        Item item = instance.items[current.index];

        if (current.currentWeight + item.weight <= instance.capacity) {

            State include = current;

            include.index++;
            include.currentWeight += item.weight;
            include.currentValue += item.value;
            include.selectedItems.push_back(item);

            st.push(include);
        }
    }

    return bestResult;
}

int main() {
    Benchmark benchmark(IterativeDFS);
    benchmark.executeBenchmark("IterativeDFS");
}
