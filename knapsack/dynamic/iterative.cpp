#include "knpsack.hpp"
#include "include/Benchmark.hpp"

KnapsackResult iterative(KnapsackInstance instance) {
    return {};
}

int main() {
    Benchmark benchmark(iterative);
    benchmark.executeBenchmark("iterative");
}
