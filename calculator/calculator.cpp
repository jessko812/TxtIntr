#include <iostream>
#include <cmath>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    // Если запустили без параметров - показываем справку
    if (argc == 1) {
        cout << "Логарифмический калькулятор" << endl;
        cout << "Использование:" << endl;
        cout << "  calculator -o (--operation) lnx число" << endl;
        cout << "  calculator -o (--operation) lgyx основание число" << endl;
        cout << endl;
        cout << "Примеры:" << endl;
        cout << "  calculator -o lnx 10" << endl;
        cout << "  calculator --operation lgyx 10 100" << endl;
        return 0;
    }

    string operation = "";
    double num1 = 0, num2 = 0;
    int operands_count = 0;

    // Обрабатываем аргументы
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        
        if (arg == "--operation" || arg == "-o") {
            if (i + 1 < argc) {
                operation = argv[i + 1];
                i++; // Пропускаем следующий аргумент (название операции)
            }
        } else {
            // Это число
            if (operands_count == 0) {
                num1 = stod(arg);
                operands_count++;
            } else if (operands_count == 1) {
                num2 = stod(arg);
                operands_count++;
            }
        }
    }

    // Проверяем операцию
    if (operation == "lnx") {
        if (operands_count != 1) {
            cout << "Ошибка: для lnx нужно одно число" << endl;
            return 1;
        }
        if (num1 <= 0) {
            cout << "Ошибка: число должно быть положительным" << endl;
            return 1;
        }
        double result = log(num1);
        cout << "ln(" << num1 << ") = " << result << endl;
    }
    else if (operation == "lgyx") {
        if (operands_count != 2) {
            cout << "Ошибка: для lgyx нужно два числа" << endl;
            return 1;
        }
        if (num1 <= 0 || num1 == 1) {
            cout << "Ошибка: основание должно быть положительным и не равно 1" << endl;
            return 1;
        }
        if (num2 <= 0) {
            cout << "Ошибка: число должно быть положительным" << endl;
            return 1;
        }
        double result = log(num2) / log(num1);
        cout << "log_" << num1 << "(" << num2 << ") = " << result << endl;
    }
    else {
        cout << "Ошибка: неизвестная операция. Используйте lnx или lgyx" << endl;
        return 1;
    }

    return 0;
}
