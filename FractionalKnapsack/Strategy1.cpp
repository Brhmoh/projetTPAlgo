#include "knpsack.hpp"
#include "include/Benchmark.hpp"

KnapsackResult Strategy1(KnapsackInstance instance) {
    return {};
}

int main() {
    Benchmark benchmark(Strategy1);
    benchmark.executeBenchmark("Strategy1");
}
