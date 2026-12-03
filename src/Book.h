#pragma once

#include "Resource.h"

// 普通图书：继承 Resource，增加作者和 ISBN。
// 借期 60 天，逾期罚款 0.20 元/天。
class Book : public Resource {
public:
    Book();
    Book(const std::string& id, const std::string& title,
         const std::string& publisher, double price, int stock,
         const std::string& author, const std::string& isbn);

    void show() const override;
    std::string typeName() const override;
    char typeCode() const override;
    int maxBorrowDays() const override;
    double fine(int overdueDays) const override;
    std::string toRecord() const override;

    bool validIsbn() const;
    static bool isValidIsbn(const std::string& isbn);

    const std::string& author() const { return author_; }
    const std::string& isbn() const { return isbn_; }

private:
    std::string author_;
    std::string isbn_;
};
