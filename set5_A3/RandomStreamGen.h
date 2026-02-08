#ifndef RAMDOMSTREAMGEN_H
#define RAMDOMSTREAMGEN_H

#include <string>
#include <vector>
#include <random>

class RandomStreamGen {
private:
  std::mt19937 gen;
  std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";

public:
  RandomStreamGen(int seed = 42) : gen(seed) {}

  std::string generateString() {
    std::uniform_int_distribution<> len_dist(1, 30);
    std::uniform_int_distribution<> char_dist(0, charset.size() - 1);

    int length = len_dist(gen);
    std::string result;
    for (int i = 0; i < length; i++) {
      result += charset[char_dist(gen)];
    }
    return result;
  }

  std::vector<std::string> generateStream(int size) {
    std::vector<std::string> stream;
    for (int i = 0; i < size; i++) {
      stream.push_back(generateString());
    }
    return stream;
  }

  std::vector<std::vector<std::string>> splitByPercentages(
    const std::vector<std::string>& stream,
    const std::vector<int>& percentages)
  {
    std::vector<std::vector<std::string>> parts;
    for (int percent : percentages) {
      int end = stream.size() * percent / 100;
      parts.push_back(std::vector<std::string>(
        stream.begin(), stream.begin() + end
      ));
    }
    return parts;
  }
};

#endif