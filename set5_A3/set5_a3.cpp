#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>
#include <cmath>
#include <fstream>
#include <algorithm>
#include <clocale>
#include "RandomStreamGen.h"
#include "HyperLogLog.h"

using namespace std;

int countUniqueExact(const vector<string>& stream) {
  unordered_set<string> unique(stream.begin(), stream.end());
  return unique.size();
}

int main() {
  setlocale(LC_ALL, "Russian");
  cout << "=== Исследование алгоритма HyperLogLog ===\n\n";

  cout << "1. Тестирование разных значений B:\n";
  cout << "====================================\n";

  RandomStreamGen gen_b(123);
  auto test_stream = gen_b.generateStream(50000);
  int exact_b = countUniqueExact(test_stream);

  cout << "Точное количество уникальных элементов: " << exact_b << "\n\n";

  for (int b = 4; b <= 12; b += 2) {
    HyperLogLog hll(b);
    for (const auto& s : test_stream) {
      hll.add(s);
    }
    double est = hll.estimate();
    double error = fabs(est - exact_b) / exact_b * 100.0;

    cout << "B=" << b << " (m=" << (1 << b) << "): оценка="
      << (int)est << ", ошибка=" << error << "%\n";
  }

  cout << "\n\n2. Эксперимент для построения графиков:\n";
  cout << "========================================\n";

  cout << "\nЭксперимент с одним потоком (100000 элементов):\n";
  cout << "------------------------------------------------------\n";

  RandomStreamGen gen1(123);
  int stream_size = 100000;
  auto full_stream = gen1.generateStream(stream_size);

  int num_steps = 20;
  int step_size = stream_size / num_steps;

  ofstream file1("graph1_data.txt");

  vector<double> estimates;
  vector<double> exact_values;

  HyperLogLog hll(10);

  cout << "Шаг\t% потока\tТочное\tОценка\tОшибка(%)\n";
  cout << "------------------------------------------------\n";

  for (int step = 0; step < num_steps; step++) {
    int start_idx = step * step_size;
    int end_idx = (step + 1) * step_size;

    for (int i = start_idx; i < end_idx && i < stream_size; i++) {
      hll.add(full_stream[i]);
    }

    vector<string> current_part(full_stream.begin(),
      full_stream.begin() + end_idx);
    int exact = countUniqueExact(current_part);
    double estimate = hll.estimate();

    file1 << step << "\t" << exact << "\t" << estimate << "\n";

    exact_values.push_back(exact);
    estimates.push_back(estimate);

    double error = fabs(estimate - exact) / exact * 100;
    cout << step << "\t" << (step + 1) * 5 << "%\t\t"
      << exact << "\t" << (int)estimate
      << "\t" << error << "%\n";
  }
  file1.close();
  cout << "\nДанные для графика 1 сохранены в graph1_data.txt\n";

  cout << "\n\nЭксперимент со статистикой (10 запусков):\n";
  cout << "-----------------------------------------------\n";

  int num_runs = 10;
  vector<vector<double>> all_estimates(num_steps);

  ofstream file2("graph2_data.txt");

  for (int run = 0; run < num_runs; run++) {
    cout << "Запуск " << (run + 1) << " из " << num_runs << "...\n";

    RandomStreamGen run_gen(123 + run * 100);
    auto run_stream = run_gen.generateStream(stream_size);
    HyperLogLog run_hll(10);

    for (int step = 0; step < num_steps; step++) {
      int start_idx = step * step_size;
      int end_idx = (step + 1) * step_size;

      for (int i = start_idx; i < end_idx && i < stream_size; i++) {
        run_hll.add(run_stream[i]);
      }

      double estimate = run_hll.estimate();
      all_estimates[step].push_back(estimate);
    }
  }

  cout << "\nСтатистика по шагам:\n";
  cout << "Шаг\t% потока\tE(N_t)\t\tσ(N_t)\n";
  cout << "----------------------------------------\n";

  for (int step = 0; step < num_steps; step++) {
    double sum = 0;
    for (double val : all_estimates[step]) {
      sum += val;
    }
    double mean = sum / num_runs;

    double variance = 0;
    for (double val : all_estimates[step]) {
      variance += (val - mean) * (val - mean);
    }
    double stddev = sqrt(variance / num_runs);

    file2 << step << "\t" << mean << "\t" << stddev << "\n";

    cout << step << "\t" << (step + 1) * 5 << "%\t\t"
      << mean << "\t\t" << stddev << "\n";
  }
  file2.close();
  cout << "\n Данные для графика 2 сохранены в graph2_data.txt\n";


  cout << "\nТестирование на потоках разного размера (B=10):\n";
  cout << "----------------------------------------------------\n";

  vector<int> test_sizes = { 10000, 50000, 100000, 200000 };
  cout << "Размер\tТочное\tОценка\tОшибка(%)\n";
  cout << "--------------------------------\n";

  for (int size : test_sizes) {
    RandomStreamGen size_gen(size);
    auto size_stream = size_gen.generateStream(size);
    int exact_size = countUniqueExact(size_stream);

    HyperLogLog hll_size(10);
    for (const auto& s : size_stream) {
      hll_size.add(s);
    }
    double est_size = hll_size.estimate();
    double error_size = fabs(est_size - exact_size) / exact_size * 100.0;

    cout << size << "\t" << exact_size << "\t" << (int)est_size
      << "\t" << error_size << "%\n";
  }

  cout << " Размер основного потока: " << stream_size << " элементов\n";
  cout << " Количество шагов анализа: " << num_steps << " (каждые 5%)\n";
  cout << " Количество запусков для статистики: " << num_runs << "\n";

  return 0;
}