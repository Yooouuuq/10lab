#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

std::vector<std::string> safeReadFile(const std::string& filename) {
    std::vector<std::string> lines;

    try {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("файл не существует или нет прав доступа.");
        }

        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }

        if (file.bad()) {
            throw std::runtime_error("ошибка при чтении данных из файла.");
        }

        file.close();
    } catch (const std::exception& e) {
        std::cerr << "Не удалось прочитать файл '" << filename
                  << "': " << e.what() << "\n";
        return {};
    }

    return lines;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    // Проверка на несуществующем файле
    auto missingData = safeReadFile("non_existent_file.txt");
    std::cout << "Прочитано строк из несуществующего файла: " << missingData.size() << "\n\n";

    // Проверка на существующем файле
    auto logData = safeReadFile("app.log");
    std::cout << "Прочитано строк из app.log: " << logData.size() << "\n";

    return 0;
}
