// OOP.Lab.5.1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Product.h"

using namespace std;

#pragma pack(push, 1)
struct PackedProduct {
    int first;
    double second;
};
#pragma pack(pop)

int main() {
    setlocale(LC_ALL, "Ukrainian");

    cout << "=== Розмiри класу ===" << endl;
    cout << "Без #pragma pack: " << sizeof(Product) << " байт" << endl;
    cout << "З #pragma pack(1): " << sizeof(PackedProduct) << " байт\n" << endl;

    // 1. Демонстрація власного винятку (ЗА ВКАЗІВНИКОМ)
    cout << "--- Тест 1: Некоректна калорiйнiсть ---" << endl;
    try {
        Product p1(-50, 2.5); // Викличе помилку
    }
    catch (CalorieException* e) { // Ловимо за вказівником
        cout << "[ЗЛОВЛЕНО ВЛАСНИЙ ВИНЯТОК]: " << e->what() << endl;
        delete e;
    }

    // 2. Демонстрація винятку-нащадка (ЗА ПОСИЛАННЯМ)
    cout << "\n--- Тест 2: Некоректна маса ---" << endl;
    try {
        Product p2;
        p2.setSecond(-1.0); // Викличе помилку
    }
    catch (MassException& e) { // Ловимо за посиланням
        cout << "[ЗЛОВЛЕНО ВИНЯТОК-НАЩАДОК]: " << e.what() << endl;
    }

    // 3. Демонстрація стандартного винятку (ЗА ЗНАЧЕННЯМ)
    cout << "\n--- Тест 3: Стандартний виняток (через makeProduct) ---" << endl;
    try {
        Product p3 = makeProduct(0, 0); // Свідомо передаємо нулі
    }
    catch (std::invalid_argument e) { // Ловимо за значенням
        cout << "[ЗЛОВЛЕНО СТАНДАРТНИЙ ВИНЯТОК]: " << e.what() << endl;
    }

    // 4. Демонстрація bad_exception
    cout << "\n--- Тест 4: bad_exception ---" << endl;
    try {
        triggerBadException();
    }
    catch (std::bad_exception& e) {
        cout << "[ЗЛОВЛЕНО BAD_EXCEPTION]: Спрацював стандартний bad_exception" << endl;
    }

    // 5. Демонстрація нормальної роботи та обчислення power()
    cout << "\n--- Тест 5: Успiшна робота програми ---" << endl;
    try {
        Product p4(250, 2.0); // 250 ккал на 100г, маса 2 кг
        p4.Display();
        cout << "Загальна калорiйнiсть продукту: " << p4.power() << " ккал" << endl;
        
        cout << "\nТестуємо префiксний iнкремент (first + 10):" << endl;
        ++p4;
        p4.Display();
    }
    catch (...) {
        cout << "Невідома помилка!" << endl;
    }

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
