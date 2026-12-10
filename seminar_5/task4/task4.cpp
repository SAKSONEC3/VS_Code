#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <windows.h>
using namespace std;

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);

    if (argc != 3) {
        cout << "Укажите входной и выходной файлы" << endl;
        return 1;
    }

    ifstream input(argv[1]);

    if (!input) {
        cout << "Не удалось открыть входной файл" << endl;
        return 1;
    }

    vector<int> numbers;
    int value;

    while (input >> value) {
        if (value != 0 && value != 1) {
            cout << "Допустимы только 0 и 1" << endl;
            return 1;
        }

        numbers.push_back(value);
    }

    if (!input.eof()) {
        cout << "Ошибка чтения данных" << endl;
        return 1;
    }

    numbers.erase(
        unique(numbers.begin(), numbers.end()),
        numbers.end()
    );

    int ones = count(numbers.begin(), numbers.end(), 1);
    int zeros = count(numbers.begin(), numbers.end(), 0);

    ofstream output(argv[2]);

    if (!output) {
        cout << "Не удалось открыть выходной файл" << endl;
        return 1;
    }

    output << ones << " " << zeros << endl;

    return 0;
}