#include "knpsack.hpp"
#include "include/Benchmark.hpp"

KnapsackResult RecursiveDFS(KnapsackInstance instance) {
    return {};
}

int main() {
    Benchmark benchmark(RecursiveDFS);
    benchmark.executeBenchmark("RecursiveDFS");
}
