// Copyright 2021 Cquest
#include "PrimeCalculator.hpp"
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include "IsPrime.hpp"

// Implementación del constructor
PrimeCalculator::PrimeCalculator(
    Queue<Encapsulator<std::string, std::vector<int64_t>, bool, bool>>
        *inputQueue,
    Queue<Encapsulator<std::string, std::vector<int64_t>,
                       std::vector<std::vector<int64_t>>, bool>> *outputQueue)
    : Assembler(inputQueue, outputQueue,
                Encapsulator<std::string, std::vector<int64_t>, bool, bool>(
                    "", {}, true, true)) {}

// Definición de la función find_primefact
void PrimeCalculator::find_primefact(int64_t start, int64_t end, int64_t number,
                                     std::vector<int64_t> &factors) {
  if (number < start)
    return;
  for (int64_t i = start; i <= end; i++) {
    if (is_prime(i)) {
      while (number % i == 0) {
        factors.push_back(i);
        number /= i;
      }
    }
  }
}

// Método run
int PrimeCalculator::run() {
  this->consumeForever();
  return 0;
}

// Método consume
void PrimeCalculator::consume(
    Encapsulator<std::string, std::vector<int64_t>, bool, bool> data) {
  std::vector<std::vector<int64_t>> factors_list;

  for (auto num : data.getSecond()) {
    std::vector<int64_t> factors;
    find_primefact(2, num, num, factors);
    factors_list.push_back(factors);
  }

  Encapsulator<std::string, std::vector<int64_t>,
               std::vector<std::vector<int64_t>>, bool>
      data2(data.getFirst(), data.getSecond(), factors_list, data.getFourth());

  produce(data2);
}
