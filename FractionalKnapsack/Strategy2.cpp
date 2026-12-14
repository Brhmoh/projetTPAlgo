#include "knpsack.hpp"
#include "include/Benchmark.hpp"

KnapsackResult Strategy2(KnapsackInstance instance) {
    return {};
}

int main() {
    Benchmark benchmark(Strategy2);
    benchmark.executeBenchmark("Strategy2");
}
