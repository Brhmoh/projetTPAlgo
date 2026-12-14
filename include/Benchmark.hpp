#include <iostream>
#include <functional>
#include <knpsack.hpp>

class Benchmark {
public:
    explicit Benchmark(const std::function<KnapsackResult(KnapsackInstance)>& algorithm);
    Benchmark(const std::function<KnapsackResult(KnapsackInstance)>& algorithm, int repetition);
    ~Benchmark() = default;

    void executeBenchmark(std::string algoName);

private:
    std::function<KnapsackResult(KnapsackInstance)> algorithm;
    int repetition = 1;
};