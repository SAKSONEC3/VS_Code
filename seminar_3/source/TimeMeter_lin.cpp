#ifndef _WIN32

#include "TimeMeter.h"
#include <ctime>
#include <vector>
#include <stdexcept>

class TimeMeter::Impl {
public:
    timespec start;
    std::vector<double> stamps;

    explicit Impl(unsigned count) : stamps(count, -1.0) {
        if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
            throw std::runtime_error("Не удалось запустить таймер");
        }
    }
};

TimeMeter::TimeMeter(unsigned count)
    : impl(std::make_unique<Impl>(count)) {
}

TimeMeter::~TimeMeter() = default;

double TimeMeter::setTimeStamp(unsigned num) {
    double& stamp = impl->stamps.at(num);

    timespec now;

    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
        throw std::runtime_error("Не удалось получить время");
    }

    stamp = static_cast<double>(now.tv_sec - impl->start.tv_sec)
            + (now.tv_nsec - impl->start.tv_nsec) / 1000000000.0;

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

#endif