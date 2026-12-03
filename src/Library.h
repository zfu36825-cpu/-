#pragma once

#include <string>
#include <vector>

#include "BorrowRecord.h"
#include "Borrower.h"
#include "Date.h"
#include "Resource.h"

enum Role {
    ROLE_NONE = 0,
    ROLE_ADMIN,
    ROLE_STUDENT,
    ROLE_TEACHER
};

// 图书馆类：整个系统的"中心"。
// 组合关系：它直接持有 vector<Resource*>、vector<Borrower*>、vector<BorrowRecord>。
class Library {
public:
    Library();
    explicit Library(const std::string& name);
    ~Library();

    // 禁止拷贝：类里管理着 new 出来的对象，拷贝会造成重复 delete。
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    const std::string& name() const { return name_; }
    const Date& today() const { return today_; }
    void setToday(const Date& date) { today_ = date; }
    void resetToday() { today_ = Date::today(); }

    // 文件读写：保存在 data 目录下的 4 个文本文件里。
    bool loadAll(const std::string& directory);
    bool saveAll(const std::string& directory) const;
    void initDefaultData();

    // ---------- 资源管理 ----------
    bool addResource(Resource* resource);
    bool removeResource(const std::string& id);
    Resource* findResource(const std::string& id) const;
    void showAllResources() const;
    void showAvailableResources() const;
    bool sortResourcesByPrice();
    double totalValue() const;
    std::size_t resourceCount() const { return resources_.size(); }
    const std::vector<Resource*>& resources() const { return resources_; }

    // ---------- 借阅人管理 ----------
    bool addBorrower(Borrower* borrower);
    bool removeBorrower(const std::string& id);
    Borrower* findBorrower(const std::string& id) const;
    void showAllBorrowers() const;
    std::size_t borrowerCount() const { return borrowers_.size(); }

    // ---------- 借书 / 还书 ----------
    bool borrowResource(Borrower* borrower, Resource* resource, std::string& message);
    bool returnResource(Borrower* borrower, Resource* resource,
                        double& fineAmount, std::string& message);
    int borrowedCountOf(const std::string& borrowerId) const;
    double totalFineOf(const std::string& borrowerId) const;
    const std::vector<BorrowRecord>& records() const { return records_; }

    // ---------- 借阅记录 ----------
    void showRecordsOf(const std::string& borrowerId) const;
    void showAllRecords() const;
    void showOverdue() const;
    double totalFine() const;

    // ---------- 登录与密码 ----------
    Role login(const std::string& id, const std::string& password, Borrower*& borrower);
    bool changePassword(const std::string& id, const std::string& oldPassword,
                        const std::string& newPassword);
    bool checkAdminPassword(const std::string& password) const;
    bool changeAdminPassword(const std::string& oldPassword, const std::string& newPassword);
    const std::string& adminPassword() const { return adminPassword_; }

private:
    void clearAll();
    bool loadResources(const std::string& path);
    bool loadBorrowers(const std::string& path);
    bool loadRecords(const std::string& path);
    bool loadAdmin(const std::string& path);

    std::string name_;
    Date today_;
    std::vector<Resource*> resources_;
    std::vector<Borrower*> borrowers_;
    std::vector<BorrowRecord> records_;
    std::string adminPassword_;
};
