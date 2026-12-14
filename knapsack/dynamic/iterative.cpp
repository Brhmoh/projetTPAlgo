#include "knpsack.hpp"
#include "include/Benchmark.hpp"

#include <algorithm>
#include <vector>

KnapsackResult iterative(KnapsackInstance instance) {
    const auto& items = instance.items;
    int n = (int)items.size();
    int W = (int)instance.capacity;

    struct Node { int item; int prev; };
    std::vector<Node> pool;

    std::vector<double> dp(W + 1, 0.0);
    std::vector<int> last(W + 1, -1);

    for (int i = 0; i < n; i++) {
        int wi = (int)items[i].weight;
        double vi = items[i].value;
        if (wi < 0 || wi > W) continue;
        for (int c = W; c >= wi; c--) {
            double take = vi + dp[c - wi];
            if (take > dp[c]) {
                dp[c] = take;
                pool.push_back({i, last[c - wi]});
                last[c] = (int)pool.size() - 1;
            }
        }
    }

    KnapsackResult res;
    res.totalValue = dp[W];
    res.totalWeight = 0.0;
    std::vector<int> picked;
    for (int node = last[W]; node != -1; node = pool[node].prev)
        picked.push_back(pool[node].item);
    std::reverse(picked.begin(), picked.end());
    for (int i : picked) {
        res.selectedItems.push_back(items[i]);
        res.totalWeight += items[i].weight;
    }
    return res;
}

int main() {
    Benchmark benchmark(iterative);
    benchmark.executeBenchmark("iterative");
}
