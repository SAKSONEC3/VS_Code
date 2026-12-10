#include "TimeMeter.h"
#include <windows.h>
#include <vector>
#include <stdexcept>

class TimeMeter::Impl {
public:
    LARGE_INTEGER start;
    LARGE_INTEGER frequency;
    std::vector<double> stamps;

    explicit Impl(unsigned count) : stamps(count, -1.0) {
        if (!QueryPerformanceFrequency(&frequency)) {
            throw std::runtime_error("Ошибка частоты таймера");
        }

        if (!QueryPerformanceCounter(&start)) {
            throw std::runtime_error("Ошибка запуска таймера");
        }
    }
};

TimeMeter::TimeMeter(unsigned count)
    : impl(std::make_unique<Impl>(count)) {
}

TimeMeter::~TimeMeter() = default;

double TimeMeter::setTimeStamp(unsigned num) {
    double& stamp = impl->stamps.at(num);

    LARGE_INTEGER now;

    if (!QueryPerformanceCounter(&now)) {
        throw std::runtime_error("Ошибка получения времени");
    }

    stamp = static_cast<double>(now.QuadPart - impl->start.QuadPart)
            / impl->frequency.QuadPart;

    return stamp;
}

double TimeMeter::getSTimeStamp(unsigned num) {
    double stamp = impl->stamps.at(num);

    if (stamp < 0) {
        throw std::logic_error("Метка ещё не установлена");
    }

    return stamp;
}

std::int64_t TimeMeter::getMSTimeStamp(unsigned num) {
    return static_cast<std::int64_t>(getSTimeStamp(num) * 1000);
}

double TimeMeter::getSDiff(unsigned first, unsigned second) {
    return getSTimeStamp(second) - getSTimeStamp(first);
}

std::int64_t TimeMeter::getMSDiff(unsigned first, unsigned second) {
    return static_cast<std::int64_t>(
        getSDiff(first, second) * 1000
    );
}

bool TimeMeter::isLess(unsigned first, unsigned second,
                       std::int64_t expected) {
    return getSDiff(first, second)
           <= static_cast<double>(expected) / 1000;
}

bool TimeMeter::isLess(unsigned num, std::int64_t expected) {
    return getSTimeStamp(num)
           <= static_cast<double>(expected) / 1000;
}