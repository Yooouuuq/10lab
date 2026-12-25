#include <iostream>
#include <fstream>
#include <string>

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
        std::cerr << "Ошибка: входной файл app.log не найден!\n";
        return 1;
    }

    std::ofstream outFile("errors.log");
    if (!outFile.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл errors.log!\n";
        return 1;
    }

    std::string line;
    int count = 0;
    while (std::getline(inFile, line)) {
        if (line.find("ERROR") != std::string::npos) {
            outFile << line << "\n";
            count++;
        }
    }

    inFile.close();
    outFile.close();

    std::cout << "Отфильтровано строк с ERROR: " << count << ". Сохранено в errors.log\n";
    return 0;
}
