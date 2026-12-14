#include "knpsack.hpp"
#include "include/Benchmark.hpp"

KnapsackResult Strategy3(KnapsackInstance instance) {
    return {};
}

int main() {
    Benchmark benchmark(Strategy3);
    benchmark.executeBenchmark("Strategy3");
}
