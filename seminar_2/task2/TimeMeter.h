#ifndef TIME_METER_H
#define TIME_METER_H

#include <memory>
#include <cstdint>

class TimeMeter {
private:
    class Impl;
    std::unique_ptr<Impl> impl;

public:
    explicit TimeMeter(unsigned count);
    ~TimeMeter();

    double setTimeStamp(unsigned num);

    double getSTimeStamp(unsigned num);
    std::int64_t getMSTimeStamp(unsigned num);

    double getSDiff(unsigned first, unsigned second);
    std::int64_t getMSDiff(unsigned first, unsigned second);

    bool isLess(unsigned first, unsigned second,
                std::int64_t expected);

    bool isLess(unsigned num, std::int64_t expected);
};

#endif