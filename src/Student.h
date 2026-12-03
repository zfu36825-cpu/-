#pragma once

#include "Borrower.h"

// 学生：继承 Borrower，增加班级字段。最多借 5 本。
class Student : public Borrower {
public:
    Student();
    Student(const std::string& id, const std::string& name,
            const std::string& department, const std::string& password,
            int maxBorrow, const std::string& className);

    void show() const override;
    std::string typeName() const override;
    char typeCode() const override;
    std::string toRecord() const override;

    const std::string& className() const { return className_; }

private:
    std::string className_;
};
