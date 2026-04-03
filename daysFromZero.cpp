#include "daysFromZero.hpp"
#include <vector>
#include <sstream>

int daysFromZero(const std::string& date) {
    int year, month, day;

    std::stringstream ss(date);
    std::string token;
    std::vector<int> numbers;

    while (std::getline(ss, token, '-')) {
        numbers.push_back(std::stoi(token));
    }

    year = numbers[0];
    month = numbers[1];
    day = numbers[2];

    static const int daysInMonth[] = { 31, 28, 31, 30, 31, 30,
                                       31, 31, 30, 31, 30, 31 };

    auto isLeapYear = [](int y) -> bool {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        };

    int maxDay = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year)) {
        maxDay = 29;
    }
    if (day < 1 || day > maxDay) {
        throw std::invalid_argument("Invalid day for given month/year");
    }

    int totalDays = 0;
    for (int y = 0; y < year; ++y) {
        totalDays += isLeapYear(y) ? 366 : 365;
    }

    for (int m = 1; m < month; ++m) {
        totalDays += daysInMonth[m - 1];
        if (m == 2 && isLeapYear(year)) {
            totalDays += 1;
        }
    }

    totalDays += day;

    return totalDays;
}