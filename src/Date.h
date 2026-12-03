#pragma once

#include <iosfwd>
#include <string>

// 日期类：借书日期、应还日期、归还日期都用它表示。
// 与 BorrowRecord 是组合关系（BorrowRecord 直接持有 Date 对象作为成员）。
class Date {
public:
    Date();
    Date(int year, int month, int day);

    static Date today();                              // 取系统当前日期
    static Date fromString(const std::string& text);  // "2026-11-23" -> Date
    static bool isValid(int year, int month, int day);

    int year() const { return year_; }
    int month() const { return month_; }
    int day() const { return day_; }

    std::string toString() const;                     // Date -> "2026-11-23"
    Date addDays(int days) const;                     // 日期加若干天
    int daysBetween(const Date& other) const;         // *this - other 的天数

    bool operator<(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator>=(const Date& other) const;
    bool operator==(const Date& other) const;
    bool operator!=(const Date& other) const;

private:
    int year_;
    int month_;
    int day_;

    // 把日期换算成"距 1970-01-01 的天数"，这样加减和比较都很简单。
    int toSerial() const;
    static Date fromSerial(int serial);
};

std::ostream& operator<<(std::ostream& os, const Date& date);
