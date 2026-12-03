#include "Resource.h"

Resource::Resource()
    : price_(0.0), stock_(0), borrowed_(0) {}

Resource::Resource(const std::string& id, const std::string& title,
                   const std::string& publisher, double price, int stock)
    : id_(id), title_(title), publisher_(publisher),
      price_(price), stock_(stock), borrowed_(0) {
    if (price_ < 0.0) {
        price_ = 0.0;
    }
    if (stock_ < 0) {
        stock_ = 0;
    }
}

Resource::~Resource() = default;

void Resource::setPrice(double price) {
    if (price >= 0.0) {
        price_ = price;
    }
}

void Resource::setState(int stock, int borrowed) {
    stock_ = stock < 0 ? 0 : stock;
    borrowed_ = borrowed < 0 ? 0 : borrowed;
    if (borrowed_ > stock_) {
        borrowed_ = stock_;
    }
}

bool Resource::borrowOne() {
    if (available() <= 0) {
        return false;
    }
    ++borrowed_;
    return true;
}

bool Resource::returnOne() {
    if (borrowed_ <= 0) {
        return false;
    }
    --borrowed_;
    return true;
}

bool Resource::addStock(int count) {
    if (count <= 0) {
        return false;
    }
    stock_ += count;
    return true;
}

bool Resource::reduceStock(int count) {
    if (count <= 0 || available() < count) {
        return false;
    }
    stock_ -= count;
    return true;
}
