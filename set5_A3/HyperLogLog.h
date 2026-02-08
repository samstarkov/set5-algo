#ifndef HYPERLOGLOG_H
#define HYPERLOGLOG_H

#include <vector>
#include <string>
#include <cmath>
#include <cstdint>

class HyperLogLog {
private:
  int b;
  int m;
  std::vector<uint8_t> registers;

  uint32_t hashString(const std::string& s) {
    uint32_t hash = 2166136261u;
    for (char c : s) {
      hash ^= static_cast<uint8_t>(c);
      hash *= 16777619u;
    }
    return hash;
  }

  int countLeadingZeros(uint32_t x) {
    if (x == 0) return 32;
    int count = 0;
    while ((x & 0x80000000) == 0) {
      count++;
      x <<= 1;
    }
    return count;
  }

  double getAlpha() const {
    if (m == 16) return 0.673;
    if (m == 32) return 0.697;
    if (m == 64) return 0.709;
    return 0.7213 / (1.0 + 1.079 / m);
  }

public:
  HyperLogLog(int bits = 10) : b(bits), m(1 << bits), registers(m, 0) {}

  void add(const std::string& value) {
    uint32_t hash = hashString(value);
    int index = hash >> (32 - b);
    int trailing = hash << b;
    int zeros = countLeadingZeros(trailing) + 1;

    if (zeros > registers[index]) {
      registers[index] = zeros;
    }
  }

  double estimate() const {
    double sum = 0;
    int zeroRegs = 0;

    for (int i = 0; i < m; i++) {
      sum += 1.0 / (1 << registers[i]);
      if (registers[i] == 0) zeroRegs++;
    }

    double estimate = getAlpha() * m * m / sum;

    if (estimate <= 2.5 * m) {
      if (zeroRegs > 0) {
        estimate = m * log((double)m / zeroRegs);
      }
    }
    else if (estimate > 143165576.53) {
      estimate = -4294967296.0 * log(1.0 - estimate / 4294967296.0);
    }

    return estimate;
  }

  void reset() {
    std::fill(registers.begin(), registers.end(), 0);
  }
};

#endif