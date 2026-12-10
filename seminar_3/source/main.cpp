#include <iostream>
#include <thread>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#endif
#include "TimeMeter.h"

using namespace std;

int main() {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    TimeMeter timer(2);

    timer.setTimeStamp(0);

    this_thread::sleep_for(chrono::milliseconds(200));

    timer.setTimeStamp(1);

    cout << "Метка 0 в секундах: "
         << timer.getSTimeStamp(0) << endl;

    cout << "Метка 0 в миллисекундах: "
         << timer.getMSTimeStamp(0) << endl;

    cout << "Метка 1 в секундах: "
         << timer.getSTimeStamp(1) << endl;

    cout << "Метка 1 в миллисекундах: "
         << timer.getMSTimeStamp(1) << endl;

    cout << "Разница в секундах: "
         << timer.getSDiff(0, 1) << endl;

    cout << "Разница в миллисекундах: "
         << timer.getMSDiff(0, 1) << endl;

    cout << "Разница не превышает 500 мс: "
         << (timer.isLess(0, 1, 500) ? "Да" : "Нет")
         << endl;

    cout << "Метка 1 не превышает 1000 мс: "
         << (timer.isLess(1, 1000) ? "Да" : "Нет")
         << endl;

    return 0;
}