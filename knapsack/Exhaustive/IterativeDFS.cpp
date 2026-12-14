#include "knpsack.hpp"
#include "include/Benchmark.hpp"

KnapsackResult IterativeDFS(KnapsackInstance instance) {
    return {};
}

int main() {
    Benchmark benchmark(IterativeDFS);
    benchmark.executeBenchmark("IterativeDFS");
}
