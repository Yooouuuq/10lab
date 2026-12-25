#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::ifstream file("app.log");
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл app.log!\n";
        return 1;
    }

    std::string line;
    std::map<std::string, int> levels;
    std::map<std::string, int> errorIps;
    std::set<std::string> uniqueIps;
    int totalRecords = 0;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t start = line.find('[');
        size_t end = line.find(']');
        if (start == std::string::npos || end == std::string::npos || end <= start + 1) {
            std::cerr << "Предупреждение: пропущена некорректная строка -> " << line << "\n";
            continue;
        }

        std::string level = line.substr(start + 1, end - start - 1);

        size_t ipStart = line.find("] ");
        if (ipStart == std::string::npos) continue;
        ipStart += 2;

        size_t ipEnd = line.find(" - ", ipStart);
        if (ipEnd == std::string::npos) {
            std::cerr << "Предупреждение: не найден IP в строке -> " << line << "\n";
            continue;
        }

        std::string ip = line.substr(ipStart, ipEnd - ipStart);

        totalRecords++;
        levels[level]++;
        uniqueIps.insert(ip);

        if (level == "ERROR") {
            errorIps[ip]++;
        }
    }
    file.close();

    std::string worstIp = "нет";
    int maxErrors = 0;
    for (const auto& [ip, count] : errorIps) {
        if (count > maxErrors) {
            maxErrors = count;
            worstIp = ip;
        }
    }

    std::ofstream report("report.txt");
    if (!report.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл report.txt!\n";
        return 1;
    }

    report << "=== ОТЧЁТ ПО АНАЛИЗУ ЛОГОВ ===\n";
    report << "Всего корректных записей: " << totalRecords << "\n";
    report << "Уникальных IP-адресов: " << uniqueIps.size() << "\n\n";
    report << "Статистика по уровням:\n";
    for (const auto& [lvl, count] : levels) {
        report << "  " << lvl << ": " << count << "\n";
    }
    report << "\nСамый проблемный IP (ERROR): ";
    if (maxErrors > 0) {
        report << worstIp << " (ошибок: " << maxErrors << ")\n";
    } else {
        report << "ошибок не обнаружено\n";
    }
    report.close();

    std::cout << "Анализ завершён. Отчёт сохранён в report.txt\n";
    return 0;
}
