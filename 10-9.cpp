#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

std::vector<std::string> loadTasks(const std::string& filename) {
    std::vector<std::string> tasks;
    std::ifstream file(filename);
    if (!file.is_open()) return tasks;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) tasks.push_back(line);
    }
    file.close();
    return tasks;
}

void saveTasks(const std::string& filename, const std::vector<std::string>& tasks) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка сохранения задач в файл!\n";
        return;
    }
    for (const auto& task : tasks) {
        file << task << "\n";
    }
    file.close();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    const std::string filename = "tasks.txt";
    std::vector<std::string> tasks = loadTasks(filename);

    while (true) {
        std::cout << "\n=== МЕНЕДЖЕР ЗАДАЧ ===\n";
        std::cout << "1. Показать задачи\n";
        std::cout << "2. Добавить задачу\n";
        std::cout << "3. Отметить задачу выполненной\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите действие: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            if (tasks.empty()) {
                std::cout << "Список задач пуст.\n";
            } else {
                for (size_t i = 0; i < tasks.size(); ++i) {
                    std::cout << (i + 1) << ". " << tasks[i] << "\n";
                }
            }
        } else if (choice == 2) {
            std::cout << "Введите текст задачи: ";
            std::string desc;
            std::getline(std::cin, desc);
            if (!desc.empty()) {
                tasks.push_back("[] " + desc);
                saveTasks(filename, tasks);
                std::cout << "Задача добавлена.\n";
            }
        } else if (choice == 3) {
            if (tasks.empty()) {
                std::cout << "Нет задач для отметки.\n";
                continue;
            }
            std::cout << "Введите номер выполненной задачи: ";
            size_t num;
            if (std::cin >> num && num >= 1 && num <= tasks.size()) {
                std::string& task = tasks[num - 1];
                if (task.rfind("[] ", 0) == 0) {
                    task.replace(0, 3, "[X] ");
                    saveTasks(filename, tasks);
                    std::cout << "Задача отмечена как выполненная!\n";
                } else {
                    std::cout << "Эта задача уже выполнена.\n";
                }
            } else {
                std::cout << "Неверный номер задачи.\n";
            }
        }
    }

    return 0;
}
