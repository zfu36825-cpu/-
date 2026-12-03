#pragma once

#include <string>

class Resource;  // 前向声明：这里只用到指针/引用，不用包含 Resource.h

// 借阅人基类（抽象类）：学生和老师的公共部分。
// 与 Resource 一样是多态的：Library 用 vector<Borrower*> 统一管理。
class Borrower {
public:
    Borrower();
    Borrower(const std::string& id, const std::string& name,
             const std::string& department, const std::string& password,
             int maxBorrow);

    virtual ~Borrower();

    const std::string& id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& department() const { return department_; }
    const std::string& password() const { return password_; }
    int maxBorrow() const { return maxBorrow_; }

    void setName(const std::string& name) { name_ = name; }
    void setDepartment(const std::string& department) { department_ = department; }
    void setPassword(const std::string& password);
    void setMaxBorrow(int maxBorrow);

    bool checkPassword(const std::string& password) const;
    bool canBorrowMore(int currentBorrowed) const;  // 判断还能不能再借

    // 纯虚函数：两类借阅人分别实现（多态）。
    virtual void show() const = 0;
    virtual std::string typeName() const = 0;
    virtual char typeCode() const = 0;
    virtual std::string toRecord() const = 0;

protected:
    std::string id_;
    std::string name_;
    std::string department_;
    std::string password_;
    int maxBorrow_;
};
