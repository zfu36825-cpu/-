#include "EResource.h"

#include <iomanip>
#include <iostream>
#include <sstream>

EResource::EResource() : sizeMB_(0.0) {}

EResource::EResource(const std::string& id, const std::string& title,
                     const std::string& publisher, double price, int stock,
                     const std::string& url, double sizeMB)
    : Resource(id, title, publisher, price, stock),
      url_(url), sizeMB_(sizeMB) {}

void EResource::show() const {
    std::ostringstream priceText;
    priceText << std::fixed << std::setprecision(2) << price_;
    std::ostringstream sizeText;
    sizeText << std::fixed << std::setprecision(1) << sizeMB_;
    std::cout << "[电子资源] " << id_ << " 《" << title_ << "》"
              << "  地址:" << url_
              << "  大小:" << sizeText.str() << "MB"
              << "  价格:" << priceText.str() << "元"
              << "  可借:" << available() << "/" << stock_ << "份"
              << "（免罚款）\n";
}

std::string EResource::typeName() const {
    return "电子资源";
}

char EResource::typeCode() const {
    return 'E';
}

int EResource::maxBorrowDays() const {
    return 15;
}

double EResource::fine(int overdueDays) const {
    (void)overdueDays;  // 电子资源不罚款
    return 0.0;
}

std::string EResource::toRecord() const {
    std::ostringstream out;
    out << typeCode() << '|' << id_ << '|' << title_ << '|' << publisher_ << '|'
        << std::fixed << std::setprecision(2) << price_ << '|'
        << stock_ << '|' << borrowed_ << '|' << url_ << '|'
        << std::setprecision(1) << sizeMB_;
    return out.str();
}
