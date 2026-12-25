#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <numeric>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::ifstream check("students_grades.csv");
    if (!check.is_open()) {
        std::ofstream out("students_grades.csv");
        out << "ФИО,Предмет,Оценка\n";
        out << "Ибатуллин Амир,Программирование,5\n";
        out << "Ибатуллин Амир,Математика,5\n";
        out << "Кузнецов Дмитрий,Программирование,4\n";
        out << "Кузнецов Дмитрий,Математика,3\n";
    }
    check.close();

    std::ifstream file("students_grades.csv");
    if (!file.is_open()) {
        std::cerr << "Ошибка: файл students_grades.csv не найден!\n";
        return 1;
    }

    std::string line;
    std::getline(file, line); // Пропуск заголовка

    std::map<std::string, std::vector<int>> studentGrades;

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string fio, subject, gradeStr;

        if (!std::getline(ss, fio, ',') ||
            !std::getline(ss, subject, ',') ||
            !std::getline(ss, gradeStr)) {
            continue;
        }

        try {
            int grade = std::stoi(gradeStr);
            studentGrades[fio].push_back(grade);
        } catch (...) {
            std::cerr << "Некорректная оценка в строке: " << line << "\n";
        }
    }
    file.close();

    std::cout << std::fixed << std::setprecision(2);
    for (const auto& [fio, grades] : studentGrades) {
        double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
        double avg = sum / grades.size();
        std::cout << fio << " — средний балл: " << avg << "\n";
    }

    return 0;
}
