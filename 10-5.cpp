#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <numeric>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    // 1. Создаём numbers.txt со случайными числами
    std::ofstream outNumbers("numbers.txt");
    if (!outNumbers.is_open()) {
        std::cerr << "Не удалось создать numbers.txt!\n";
        return 1;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100);

    for (int i = 0; i < 10; ++i) {
        outNumbers << dist(gen) << "\n";
    }
    outNumbers.close();

    // 2. Читаем numbers.txt
    std::ifstream inNumbers("numbers.txt");
    if (!inNumbers.is_open()) {
        std::cerr << "Не удалось открыть numbers.txt!\n";
        return 1;
    }

    std::vector<int> nums;
    int val;
    while (inNumbers >> val) {
        nums.push_back(val);
    }
    inNumbers.close();

    if (nums.empty()) return 1;

    int sum = std::accumulate(nums.begin(), nums.end(), 0);
    double average = static_cast<double>(sum) / nums.size();

    // 3. Записываем результат в result.txt
    std::ofstream outResult("result.txt");
    if (!outResult.is_open()) {
        std::cerr << "Не удалось создать result.txt!\n";
        return 1;
    }

    outResult << "Количество чисел: " << nums.size() << "\n";
    outResult << "Сумма: " << sum << "\n";
    outResult << "Среднее арифметическое: " << average << "\n";
    outResult.close();

    std::cout << "Готово! Сумма = " << sum << ", среднее = " << average << ". Записано в result.txt\n";
    return 0;
}
