// Copyright 2024 Cquest
#include "IsPrime.hpp"
#include <cstdint>
// Helper function to check if a number is prime
bool is_prime(int64_t number) {
  if (number <= 1)
    return false;
  for (int64_t i = 2; i * i <= number; ++i) {
    if (number % i == 0)
      return false;
  }
  return true;
}
