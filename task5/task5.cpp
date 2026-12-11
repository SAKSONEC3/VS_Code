#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <numeric>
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

    int n;

    if (!(input >> n) || n <= 0 || n % 2 != 0) {
        cout << "Количество карточек должно быть положительным и чётным"
             << endl;
        return 1;
    }

    vector<int> cards(n);

    for (int i = 0; i < n; i++) {
        if (!(input >> cards[i])) {
            cout << "Ошибка чтения карточек" << endl;
            return 1;
        }
    }

    sort(cards.begin(), cards.end());

    long long smallSum = accumulate(
        cards.begin(), cards.begin() + n / 2, 0LL
    );

    long long largeSum = accumulate(
        cards.begin() + n / 2, cards.end(), 0LL
    );

    ofstream output(argv[2]);

    if (!output) {
        cout << "Не удалось открыть выходной файл" << endl;
        return 1;
    }

    output << largeSum - smallSum << endl;

    return 0;
}