#include "Book.h"

#include <iomanip>
#include <iostream>
#include <sstream>

Book::Book() = default;

Book::Book(const std::string& id, const std::string& title,
           const std::string& publisher, double price, int stock,
           const std::string& author, const std::string& isbn)
    : Resource(id, title, publisher, price, stock),
      author_(author), isbn_(isbn) {}

void Book::show() const {
    std::ostringstream priceText;
    priceText << std::fixed << std::setprecision(2) << price_;
    std::cout << "[图书] " << id_ << " 《" << title_ << "》"
              << "  作者:" << author_
              << "  ISBN:" << isbn_
              << "  出版社:" << publisher_
              << "  价格:" << priceText.str() << "元"
              << "  可借:" << available() << "/" << stock_ << "本\n";
}

std::string Book::typeName() const {
    return "图书";
}

char Book::typeCode() const {
    return 'B';
}

int Book::maxBorrowDays() const {
    return 60;
}

double Book::fine(int overdueDays) const {
    if (overdueDays <= 0) {
        return 0.0;
    }
    return 0.20 * overdueDays;
}

std::string Book::toRecord() const {
    std::ostringstream out;
    out << typeCode() << '|' << id_ << '|' << title_ << '|' << publisher_ << '|'
        << std::fixed << std::setprecision(2) << price_ << '|'
        << stock_ << '|' << borrowed_ << '|' << author_ << '|' << isbn_;
    return out.str();
}

bool Book::validIsbn() const {
    return isValidIsbn(isbn_);
}

bool Book::isValidIsbn(const std::string& isbn) {
    if (isbn.size() != 13) {
        return false;
    }
    for (char ch : isbn) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}
