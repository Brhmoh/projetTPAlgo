#include "knpsack.hpp"
#include "include/Benchmark.hpp"

KnapsackResult Recursive(KnapsackInstance instance) {
    return {};
}

int main() {
    Benchmark benchmark(Recursive);
    benchmark.executeBenchmark("Recursive");
}
