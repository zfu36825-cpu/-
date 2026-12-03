#include "Student.h"

#include <iostream>
#include <sstream>

Student::Student() = default;

Student::Student(const std::string& id, const std::string& name,
                 const std::string& department, const std::string& password,
                 int maxBorrow, const std::string& className)
    : Borrower(id, name, department, password, maxBorrow),
      className_(className) {}

void Student::show() const {
    std::cout << "[学生] 学号:" << id_
              << "  姓名:" << name_
              << "  院系:" << department_
              << "  班级:" << className_
              << "  最多可借:" << maxBorrow_ << "本\n";
}

std::string Student::typeName() const {
    return "学生";
}

char Student::typeCode() const {
    return 'S';
}

std::string Student::toRecord() const {
    std::ostringstream out;
    out << typeCode() << '|' << id_ << '|' << name_ << '|' << department_ << '|'
        << maxBorrow_ << '|' << password_ << '|' << className_;
    return out.str();
}
