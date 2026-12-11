#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <windows.h>
using namespace std;

void print(const vector<int>& numbers) {
    copy(numbers.begin(), numbers.end(),
         ostream_iterator<int>(cout, " "));
    cout << endl;
}

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);

    if (argc != 2) {
        cout << "Укажите входной файл" << endl;
        return 1;
    }

    ifstream input(argv[1]);

    if (!input) {
        cout << "Не удалось открыть входной файл" << endl;
        return 1;
    }

    int n, a, b;

    if (!(input >> n >> a >> b) || n < 0 || a > b) {
        cout << "Некорректные исходные данные" << endl;
        return 1;
    }

    vector<int> numbers(n);

    for (int& value : numbers) {
        if (!(input >> value)) {
            cout << "Ошибка чтения массива" << endl;
            return 1;
        }
    }

    cout << "Исходный массив: ";
    print(numbers);

    numbers.erase(
        remove_if(numbers.begin(), numbers.end(),
                  [a, b](int value) {
                      return value < a || value > b;
                  }),
        numbers.end()
    );

    cout << "Массив в диапазоне: ";
    print(numbers);

    bool removed = false;

    if (!numbers.empty()) {
        auto maximum = max_element(numbers.begin(), numbers.end());

        auto even = find_if(
            maximum + 1, numbers.end(),
            [](int value) {
                return value % 2 == 0;
            }
        );

        if (even != numbers.end()) {
            cout << "Позиция удалённого элемента: "
                 << distance(numbers.begin(), even) + 1 << endl;

            cout << "Значение удалённого элемента: "
                 << *even << endl;

            numbers.erase(even);
            removed = true;
        }
    }

    if (!removed) {
        cout << "Элемент для удаления не найден" << endl;
    }

    cout << "Массив после удаления: ";
    print(numbers);

    cout << "Положительных чисел: "
         << count_if(numbers.begin(), numbers.end(),
                     [](int value) {
                         return value > 0;
                     })
         << endl;

    cout << "Отрицательных чисел: "
         << count_if(numbers.begin(), numbers.end(),
                     [](int value) {
                         return value < 0;
                     })
         << endl;

    return 0;
}