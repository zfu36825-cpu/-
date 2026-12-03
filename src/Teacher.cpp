#include "Teacher.h"

#include <iostream>
#include <sstream>

Teacher::Teacher() = default;

Teacher::Teacher(const std::string& id, const std::string& name,
                 const std::string& department, const std::string& password,
                 int maxBorrow, const std::string& title)
    : Borrower(id, name, department, password, maxBorrow),
      title_(title) {}

void Teacher::show() const {
    std::cout << "[教师] 工号:" << id_
              << "  姓名:" << name_
              << "  院系:" << department_
              << "  职称:" << title_
              << "  最多可借:" << maxBorrow_ << "本\n";
}

std::string Teacher::typeName() const {
    return "教师";
}

char Teacher::typeCode() const {
    return 'T';
}

std::string Teacher::toRecord() const {
    std::ostringstream out;
    out << typeCode() << '|' << id_ << '|' << name_ << '|' << department_ << '|'
        << maxBorrow_ << '|' << password_ << '|' << title_;
    return out.str();
}
