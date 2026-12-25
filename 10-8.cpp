#include <iostream>
#include <fstream>
#include <string>
#include <map>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::ifstream inFile("app.log");
    if (!inFile.is_open()) {
        std::cerr << "Ошибка: файл app.log не найден!\n";
        return 1;
    }

    std::map<std::string, int> stats = {
        {"ERROR", 0},
        {"WARNING", 0},
        {"INFO", 0}
    };

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.find("[ERROR]") != std::string::npos) {
            stats["ERROR"]++;
        } else if (line.find("[WARNING]") != std::string::npos) {
            stats["WARNING"]++;
        } else if (line.find("[INFO]") != std::string::npos) {
            stats["INFO"]++;
        }
    }
    inFile.close();

    std::ofstream report("report.txt");
    if (!report.is_open()) {
        std::cerr << "Ошибка: не удалось открыть report.txt!\n";
        return 1;
    }

    std::cout << "Статистика по логам:\n";
    report << "Статистика по логам:\n";

    for (const auto& [level, count] : stats) {
        std::cout << level << ": " << count << "\n";
        report << level << ": " << count << "\n";
    }

    report.close();
    std::cout << "Результаты также сохранены в report.txt\n";
    return 0;
}
