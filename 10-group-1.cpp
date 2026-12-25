#include <iostream>
#include <fstream>
#include <sstream>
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

    std::ifstream check("sales.csv");
    if (!check.is_open()) {
        std::ofstream out("sales.csv");
        out << "Товар,Цена,Количество\n";
        out << "Ноутбук,55000,3\n";
        out << "Мышь,1200,15\n";
        out << "Клавиатура,3500,8\n";
        out << "Мышь,1200,10\n";
    }
    check.close();

    std::ifstream file("sales.csv");
    if (!file.is_open()) {
        std::cerr << "Ошибка: файл sales.csv не найден!\n";
        return 1;
    }

    std::string line;
    std::getline(file, line); // Пропускаем заголовок

    double totalRevenue = 0.0;
    std::map<std::string, int> productCounts;

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string item, priceStr, qtyStr;

        if (!std::getline(ss, item, ',') ||
            !std::getline(ss, priceStr, ',') ||
            !std::getline(ss, qtyStr)) {
            continue;
        }

        try {
            double price = std::stod(priceStr);
            int qty = std::stoi(qtyStr);
            totalRevenue += price * qty;
            productCounts[item] += qty;
        } catch (...) {
            std::cerr << "Ошибка формата в строке: " << line << "\n";
        }
    }
    file.close();

    std::string bestProduct;
    int maxQty = 0;
    for (const auto& [name, qty] : productCounts) {
        if (qty > maxQty) {
            maxQty = qty;
            bestProduct = name;
        }
    }

    std::cout << "Общая выручка: " << totalRevenue << " руб.\n";
    if (!bestProduct.empty()) {
        std::cout << "Самый продаваемый товар: " << bestProduct << " (" << maxQty << " шт.)\n";
    }

    return 0;
}
