#pragma once

#include "Resource.h"

// 期刊/杂志：继承 Resource，增加期号和月份。
// 借期 7 天，逾期罚款 0.50 元/天。
class Magazine : public Resource {
public:
    Magazine();
    Magazine(const std::string& id, const std::string& title,
             const std::string& publisher, double price, int stock,
             int issue, int month);

    void show() const override;
    std::string typeName() const override;
    char typeCode() const override;
    int maxBorrowDays() const override;
    double fine(int overdueDays) const override;
    std::string toRecord() const override;

    int issue() const { return issue_; }
    int month() const { return month_; }

private:
    int issue_;
    int month_;
};
