#include <iostream>
#include <fstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

void printNotes(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Файл " << filename << " пока не создан или недоступен.\n";
        return;
    }

    std::cout << "\n--- Содержимое файла " << filename << " ---\n";
    std::string line;
    int idx = 1;
    while (std::getline(file, line)) {
        std::cout << idx++ << ". " << line << "\n";
    }
    file.close();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    const std::string filename = "notes.txt";
    std::ofstream file(filename, std::ios::app);
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для записи!\n";
        return 1;
    }

    std::cout << "Введите строки для сохранения в notes.txt (пустая строка — завершить ввод):\n";
    std::string text;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, text);
        if (text.empty()) break;
        file << text << "\n";
    }
    file.close();

    printNotes(filename);
    return 0;
}
