#include <iostream>
#include <fstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

void createSampleLog(const std::string& filename) {
    std::ifstream check(filename);
    if (check.is_open()) return;

    std::ofstream out(filename);
    out << "2026-10-15 14:23:01 [ERROR] 192.168.1.5 - Database connection failed\n";
    out << "2026-10-15 14:24:15 [INFO] 10.0.0.12 - User login successful\n";
    out << "2026-10-15 14:25:30 [ERROR] 192.168.1.5 - Timeout\n";
    out << "2026-10-15 14:26:10 [WARNING] 10.0.0.15 - High memory usage\n";
}

void filterErrors(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Файл " << filename << " не найден!\n";
        return;
    }

    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        lineNum++;
        if (line.find("ERROR") != std::string::npos) {
            std::cout << "Строка " << lineNum << ": " << line << "\n";
        }
    }
    file.close();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    createSampleLog("app.log");
    filterErrors("app.log");
    return 0;
}
