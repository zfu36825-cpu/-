#include "Date.h"

#include <ctime>
#include <ostream>
#include <sstream>

namespace {

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    static const int table[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return table[month - 1];
}

}  // namespace

Date::Date() : year_(1970), month_(1), day_(1) {}

Date::Date(int year, int month, int day) : year_(year), month_(month), day_(day) {}

Date Date::today() {
    std::time_t now = std::time(nullptr);
    std::tm local = {};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    return Date(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}

Date Date::fromString(const std::string& text) {
    int year = 0;
    int month = 0;
    int day = 0;
    char dash1 = 0;
    char dash2 = 0;
    std::istringstream in(text);
    if (!(in >> year >> dash1 >> month >> dash2 >> day) || dash1 != '-' || dash2 != '-') {
        return Date();
    }
    if (!isValid(year, month, day)) {
        return Date();
    }
    return Date(year, month, day);
}

bool Date::isValid(int year, int month, int day) {
    if (year < 1900 || year > 2100) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }
    if (day < 1 || day > daysInMonth(year, month)) {
        return false;
    }
    return true;
}

std::string Date::toString() const {
    char buffer[16] = {0};
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", year_, month_, day_);
    return std::string(buffer);
}

Date Date::addDays(int days) const {
    return fromSerial(toSerial() + days);
}

int Date::daysBetween(const Date& other) const {
    return toSerial() - other.toSerial();
}

bool Date::operator<(const Date& other) const {
    return toSerial() < other.toSerial();
}

bool Date::operator<=(const Date& other) const {
    return toSerial() <= other.toSerial();
}

bool Date::operator>(const Date& other) const {
    return toSerial() > other.toSerial();
}

bool Date::operator>=(const Date& other) const {
    return toSerial() >= other.toSerial();
}

bool Date::operator==(const Date& other) const {
    return year_ == other.year_ && month_ == other.month_ && day_ == other.day_;
}

bool Date::operator!=(const Date& other) const {
    return !(*this == other);
}

// 公历日期 -> 连续天数（Howard Hinnant 的算法，避免手写闰年判断）。
int Date::toSerial() const {
    int year = year_;
    const int month = month_;
    year -= month <= 2;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yearOfEra = static_cast<unsigned>(year - era * 400);
    const unsigned dayOfYear =
        (153u * static_cast<unsigned>(month + (month > 2 ? -3 : 9)) + 2u) / 5u +
        static_cast<unsigned>(day_) - 1u;
    const unsigned dayOfEra =
        yearOfEra * 365u + yearOfEra / 4u - yearOfEra / 100u + dayOfYear;
    return era * 146097 + static_cast<int>(dayOfEra) - 719468;
}

Date Date::fromSerial(int serial) {
    serial += 719468;
    const int era = (serial >= 0 ? serial : serial - 146096) / 146097;
    const unsigned dayOfEra = static_cast<unsigned>(serial - era * 146097);
    const unsigned yearOfEra =
        (dayOfEra - dayOfEra / 1460u + dayOfEra / 36524u - dayOfEra / 146096u) / 365u;
    const int year = static_cast<int>(yearOfEra) + era * 400;
    const unsigned dayOfYear =
        dayOfEra - (365u * yearOfEra + yearOfEra / 4u - yearOfEra / 100u);
    const unsigned monthPart = (5u * dayOfYear + 2u) / 153u;
    const unsigned day = dayOfYear - (153u * monthPart + 2u) / 5u + 1u;
    const int month = static_cast<int>(monthPart) + (monthPart < 10u ? 3 : -9);
    return Date(year + (month <= 2 ? 1 : 0), month, static_cast<int>(day));
}

std::ostream& operator<<(std::ostream& os, const Date& date) {
    os << date.toString();
    return os;
}
