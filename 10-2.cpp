#include <iostream>
#include <fstream>
#include <vector>
#include <numeric>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    // Создаём тестовый файл, если его нет
    std::ifstream check("numbers.txt");
    if (!check.is_open()) {
        std::ofstream out("numbers.txt");
        out << "12.5\n40\n7.5\n25\n15\n";
    }
    check.close();

    std::ifstream file("numbers.txt");
    if (!file.is_open()) {
        std::cerr << "Ошибка: файл numbers.txt не найден!\n";
        return 1;
    }

    std::vector<double> numbers;
    double num;
    while (file >> num) {
        numbers.push_back(num);
    }
    file.close();

    if (numbers.empty()) {
        std::cerr << "Ошибка: в файле нет корректных чисел!\n";
        return 1;
    }

    double sum = std::accumulate(numbers.begin(), numbers.end(), 0.0);
    double avg = sum / numbers.size();
    double maxVal = *std::max_element(numbers.begin(), numbers.end());

    std::cout << "Сумма: " << sum << "\n";
    std::cout << "Среднее: " << avg << "\n";
    std::cout << "Максимум: " << maxVal << "\n";

    return 0;
}
