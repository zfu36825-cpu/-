#include "Borrower.h"

Borrower::Borrower() : maxBorrow_(0) {}

Borrower::Borrower(const std::string& id, const std::string& name,
                   const std::string& department, const std::string& password,
                   int maxBorrow)
    : id_(id), name_(name), department_(department),
      password_(password), maxBorrow_(maxBorrow) {
    if (maxBorrow_ < 0) {
        maxBorrow_ = 0;
    }
}

Borrower::~Borrower() = default;

void Borrower::setPassword(const std::string& password) {
    if (!password.empty()) {
        password_ = password;
    }
}

void Borrower::setMaxBorrow(int maxBorrow) {
    if (maxBorrow >= 0) {
        maxBorrow_ = maxBorrow;
    }
}

bool Borrower::checkPassword(const std::string& password) const {
    return password_ == password;
}

bool Borrower::canBorrowMore(int currentBorrowed) const {
    return currentBorrowed < maxBorrow_;
}
