#include "Magazine.h"

#include <iomanip>
#include <iostream>
#include <sstream>

Magazine::Magazine() : issue_(0), month_(0) {}

Magazine::Magazine(const std::string& id, const std::string& title,
                   const std::string& publisher, double price, int stock,
                   int issue, int month)
    : Resource(id, title, publisher, price, stock),
      issue_(issue), month_(month) {}

void Magazine::show() const {
    std::ostringstream priceText;
    priceText << std::fixed << std::setprecision(2) << price_;
    std::cout << "[期刊] " << id_ << " 《" << title_ << "》"
              << "  期号:" << issue_
              << "  月份:" << month_ << "月"
              << "  出版社:" << publisher_
              << "  价格:" << priceText.str() << "元"
              << "  可借:" << available() << "/" << stock_ << "本\n";
}

std::string Magazine::typeName() const {
    return "期刊";
}

char Magazine::typeCode() const {
    return 'M';
}

int Magazine::maxBorrowDays() const {
    return 7;
}

double Magazine::fine(int overdueDays) const {
    if (overdueDays <= 0) {
        return 0.0;
    }
    return 0.50 * overdueDays;
}

std::string Magazine::toRecord() const {
    std::ostringstream out;
    out << typeCode() << '|' << id_ << '|' << title_ << '|' << publisher_ << '|'
        << std::fixed << std::setprecision(2) << price_ << '|'
        << stock_ << '|' << borrowed_ << '|' << issue_ << '|' << month_;
    return out.str();
}
