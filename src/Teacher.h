#pragma once

#include "Borrower.h"

// 教师：继承 Borrower，增加职称字段。最多借 10 本。
class Teacher : public Borrower {
public:
    Teacher();
    Teacher(const std::string& id, const std::string& name,
            const std::string& department, const std::string& password,
            int maxBorrow, const std::string& title);

    void show() const override;
    std::string typeName() const override;
    char typeCode() const override;
    std::string toRecord() const override;

    const std::string& title() const { return title_; }

private:
    std::string title_;
};
