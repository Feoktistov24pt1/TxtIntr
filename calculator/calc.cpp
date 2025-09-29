#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstring>

using namespace std;

void printHelp() {
    cout << "Калькулятор (аддитивный) Вариант 1\n";
    cout << "Использование:\n";
    cout << "  calculator -o summa|sub число1 число2 [число3] [число4]\n";
    cout << "\nОперации:\n";
    cout << "  summa — сумма всех чисел\n";
    cout << "  sub   — из первого числа вычесть все остальные\n";
    cout << "\nПримеры:\n";
    cout << "  calculator -o summa 10 20 30\n";
    cout << "  calculator -o sub 100 10 5\n";
}

//Является ли строка числом
bool isNumber(const string& s) {
    if (s.empty()) return false;
    char* end;
    strtod(s.c_str(), &end);
    return end != s.c_str() && *end == '\0';
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        printHelp();
        return 0;
    }

    string operation = "";
    vector<double> operands;

    for (int i = 1; i < argc; ++i) {
        if (string(argv[i]) == "-o" || string(argv[i]) == "--operation") {
            if (i + 1 < argc) {
                operation = argv[++i];
            } else {
                cerr << "После -o или --operation требуется название операции\n";
                return 1;
            }
        } else if (isNumber(argv[i])) {
            operands.push_back(stod(argv[i]));
        } else {
            cerr << "Неизвестный аргумент '" << argv[i] << "'\n";
            printHelp();
            return 1;
        }
    }

    // Проверка обязательных параметров
    if (operation.empty()) {
        cerr << "Операция не указана\n";
        printHelp();
        return 1;
    }

    if (operands.size() < 2 || operands.size() > 4) {
        cerr << "Количество операндов должно быть от 2 до 4\n";
        printHelp();
        return 1;
    }

    double result = 0.0;

    if (operation == "summa") {
    	for (double num : operands) {
        	result += num;
    	}
    	cout << "Сумма: " << result << endl;
	} else if (operation == "sub") {
    	result = operands[0];
    	for (size_t i = 1; i < operands.size(); ++i) {
        	result -= operands[i];
    	}
    	cout << "Разность: " << result << endl;
	} else {
    	cerr << "Неизвестная операция '" << operation << "'\n";
    	printHelp();
    return 1;
}
    

    return 0;
}
