#include "Library.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "Book.h"
#include "EResource.h"
#include "Magazine.h"
#include "Student.h"
#include "Teacher.h"
#include "Utils.h"

namespace {

// 读文件时把 "12.50" 这样的字符串转成 double，把 "3" 转成 int。
double toDouble(const std::string& text) {
    return std::atof(text.c_str());
}

int toInt(const std::string& text) {
    return std::atoi(text.c_str());
}

std::string stateText(const BorrowRecord& record, const Date& today) {
    if (record.isReturned()) {
        return "已归还";
    }
    const int days = record.overdueDays(today);
    if (days > 0) {
        std::ostringstream out;
        out << "逾期" << days << "天";
        return out.str();
    }
    return "借阅中";
}

}  // namespace

Library::Library() : Library("图书馆借阅管理系统") {}

Library::Library(const std::string& name)
    : name_(name), today_(Date::today()), adminPassword_("admin123") {}

Library::~Library() {
    clearAll();
}

void Library::clearAll() {
    for (Resource* resource : resources_) {
        delete resource;
    }
    resources_.clear();
    for (Borrower* borrower : borrowers_) {
        delete borrower;
    }
    borrowers_.clear();
    records_.clear();
}

// ==================== 文件读写 ====================

bool Library::loadAll(const std::string& directory) {
    const std::string resourcePath = directory + "/resources.txt";
    const std::string borrowerPath = directory + "/borrowers.txt";
    const std::string recordPath = directory + "/records.txt";
    const std::string adminPath = directory + "/admin.txt";

    clearAll();

    const bool resourceOk = loadResources(resourcePath);
    loadBorrowers(borrowerPath);  // 借阅人文件缺失不算致命错误
    loadRecords(recordPath);
    loadAdmin(adminPath);

    return resourceOk;
}

bool Library::loadResources(const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) {
        return false;
    }
    std::string line;
    while (std::getline(in, line)) {
        line = utils::trim(line);
        if (line.empty()) {
            continue;
        }
        const std::vector<std::string> parts = utils::split(line, '|');
        if (parts.size() < 7) {
            continue;
        }
        const char type = parts[0].empty() ? '?' : parts[0][0];
        const std::string& id = parts[1];
        const std::string& title = parts[2];
        const std::string& publisher = parts[3];
        const double price = toDouble(parts[4]);
        const int stock = toInt(parts[5]);
        const int borrowed = toInt(parts[6]);

        Resource* resource = nullptr;
        if (type == 'B' && parts.size() >= 9) {
            resource = new Book(id, title, publisher, price, stock, parts[7], parts[8]);
        } else if (type == 'M' && parts.size() >= 9) {
            resource = new Magazine(id, title, publisher, price, stock,
                                    toInt(parts[7]), toInt(parts[8]));
        } else if (type == 'E' && parts.size() >= 9) {
            resource = new EResource(id, title, publisher, price, stock,
                                     parts[7], toDouble(parts[8]));
        }
        if (resource != nullptr) {
            resource->setState(stock, borrowed);
            resources_.push_back(resource);
        }
    }
    return true;
}

bool Library::loadBorrowers(const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) {
        return false;
    }
    std::string line;
    while (std::getline(in, line)) {
        line = utils::trim(line);
        if (line.empty()) {
            continue;
        }
        const std::vector<std::string> parts = utils::split(line, '|');
        if (parts.size() < 7) {
            continue;
        }
        const char type = parts[0].empty() ? '?' : parts[0][0];
        Borrower* borrower = nullptr;
        if (type == 'S') {
            borrower = new Student(parts[1], parts[2], parts[3], parts[5],
                                   toInt(parts[4]), parts[6]);
        } else if (type == 'T') {
            borrower = new Teacher(parts[1], parts[2], parts[3], parts[5],
                                   toInt(parts[4]), parts[6]);
        }
        if (borrower != nullptr) {
            borrowers_.push_back(borrower);
        }
    }
    return true;
}

bool Library::loadRecords(const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) {
        return false;
    }
    std::string line;
    while (std::getline(in, line)) {
        line = utils::trim(line);
        if (line.empty()) {
            continue;
        }
        BorrowRecord record;
        if (BorrowRecord::fromRecord(line, record) &&
            findResource(record.resourceId()) != nullptr) {
            records_.push_back(record);
        }
    }
    return true;
}

bool Library::loadAdmin(const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) {
        return false;
    }
    std::string line;
    if (std::getline(in, line)) {
        line = utils::trim(line);
        if (!line.empty()) {
            adminPassword_ = line;
        }
    }
    return true;
}

bool Library::saveAll(const std::string& directory) const {
    if (!utils::ensureDirectory(directory)) {
        return false;
    }

    {
        std::ofstream out((directory + "/resources.txt").c_str());
        if (!out) {
            return false;
        }
        for (const Resource* resource : resources_) {
            out << resource->toRecord() << '\n';
        }
    }
    {
        std::ofstream out((directory + "/borrowers.txt").c_str());
        if (!out) {
            return false;
        }
        for (const Borrower* borrower : borrowers_) {
            out << borrower->toRecord() << '\n';
        }
    }
    {
        std::ofstream out((directory + "/records.txt").c_str());
        if (!out) {
            return false;
        }
        for (const BorrowRecord& record : records_) {
            out << record.toRecord() << '\n';
        }
    }
    {
        std::ofstream out((directory + "/admin.txt").c_str());
        if (!out) {
            return false;
        }
        out << adminPassword_ << '\n';
    }
    return true;
}

// ==================== 默认数据 ====================

void Library::initDefaultData() {
    clearAll();
    adminPassword_ = "admin123";

    resources_.push_back(new Book("B001", "C++ Primer", "电子工业出版社", 128.0, 3,
                                  "Stanley B. Lippman", "9787121353559"));
    resources_.push_back(new Book("B002", "Effective C++", "人民邮电出版社", 89.0, 2,
                                  "Scott Meyers", "9787115521292"));
    resources_.push_back(new Book("B003", "深入理解计算机系统", "机械工业出版社", 139.0, 2,
                                  "Randal E. Bryant", "9787111544937"));
    resources_.push_back(new Magazine("M001", "读者", "读者出版传媒", 10.0, 3, 12, 11));
    resources_.push_back(new Magazine("M002", "国家地理中文版", "华夏地理", 30.0, 1, 8, 10));
    resources_.push_back(new EResource("E001", "C++ 标准库参考手册", "cppreference.com", 0.0, 5,
                                       "https://zh.cppreference.com", 12.5));
    resources_.push_back(new EResource("E002", "数据结构与算法公开课", "中国大学MOOC", 0.0, 8,
                                       "https://www.icourse163.org", 860.0));

    borrowers_.push_back(new Student("2023001", "张三", "计算机学院", "123456", 5, "计科2301"));
    borrowers_.push_back(new Student("2023002", "李四", "计算机学院", "123456", 5, "计科2302"));
    borrowers_.push_back(new Student("2023003", "王五", "软件学院", "123456", 5, "软工2301"));
    borrowers_.push_back(new Teacher("T1001", "刘老师", "计算机学院", "123456", 10, "副教授"));
    borrowers_.push_back(new Teacher("T1002", "陈老师", "软件学院", "123456", 10, "讲师"));

    // 造一条已经逾期的记录：20 天前借的期刊（借期 7 天），应还在 13 天前。
    const Date borrowDate = today_.addDays(-20);
    BorrowRecord record("2023001", "M001", borrowDate, 7);
    records_.push_back(record);
    if (Resource* magazine = findResource("M001")) {
        magazine->borrowOne();
    }
}

// ==================== 资源管理 ====================

bool Library::addResource(Resource* resource) {
    if (resource == nullptr) {
        return false;
    }
    if (findResource(resource->id()) != nullptr) {
        return false;
    }
    resources_.push_back(resource);
    return true;
}

bool Library::removeResource(const std::string& id) {
    for (std::size_t i = 0; i < resources_.size(); ++i) {
        if (resources_[i]->id() == id) {
            // 还有未还记录时不允许删除，防止记录指向不存在的资源。
            for (const BorrowRecord& record : records_) {
                if (!record.isReturned() && record.resourceId() == id) {
                    return false;
                }
            }
            delete resources_[i];
            resources_.erase(resources_.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

Resource* Library::findResource(const std::string& id) const {
    for (Resource* resource : resources_) {
        if (resource->id() == id) {
            return resource;
        }
    }
    return nullptr;
}

void Library::showAllResources() const {
    if (resources_.empty()) {
        std::cout << "暂无资源。\n";
        return;
    }
    for (const Resource* resource : resources_) {
        resource->show();  // 多态调用：实际执行 Book/Magazine/EResource 的 show
    }
}

void Library::showAvailableResources() const {
    bool any = false;
    for (const Resource* resource : resources_) {
        if (resource->available() > 0) {
            resource->show();
            any = true;
        }
    }
    if (!any) {
        std::cout << "当前没有可借资源。\n";
    }
}

bool Library::sortResourcesByPrice() {
    if (resources_.size() < 2) {
        return false;
    }
    std::sort(resources_.begin(), resources_.end(),
              [](const Resource* left, const Resource* right) {
                  if (std::fabs(left->price() - right->price()) < 1e-9) {
                      return left->id() < right->id();
                  }
                  return left->price() < right->price();
              });
    return true;
}

double Library::totalValue() const {
    double total = 0.0;
    for (const Resource* resource : resources_) {
        total += resource->price() * resource->stock();
    }
    return total;
}

// ==================== 借阅人管理 ====================

bool Library::addBorrower(Borrower* borrower) {
    if (borrower == nullptr) {
        return false;
    }
    if (findBorrower(borrower->id()) != nullptr) {
        return false;
    }
    borrowers_.push_back(borrower);
    return true;
}

bool Library::removeBorrower(const std::string& id) {
    for (std::size_t i = 0; i < borrowers_.size(); ++i) {
        if (borrowers_[i]->id() == id) {
            for (const BorrowRecord& record : records_) {
                if (!record.isReturned() && record.borrowerId() == id) {
                    return false;
                }
            }
            delete borrowers_[i];
            borrowers_.erase(borrowers_.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

Borrower* Library::findBorrower(const std::string& id) const {
    for (Borrower* borrower : borrowers_) {
        if (borrower->id() == id) {
            return borrower;
        }
    }
    return nullptr;
}

void Library::showAllBorrowers() const {
    if (borrowers_.empty()) {
        std::cout << "暂无借阅人。\n";
        return;
    }
    for (const Borrower* borrower : borrowers_) {
        borrower->show();
    }
}

// ==================== 借书 / 还书 ====================

int Library::borrowedCountOf(const std::string& borrowerId) const {
    int count = 0;
    for (const BorrowRecord& record : records_) {
        if (!record.isReturned() && record.borrowerId() == borrowerId) {
            ++count;
        }
    }
    return count;
}

double Library::totalFineOf(const std::string& borrowerId) const {
    double total = 0.0;
    for (const BorrowRecord& record : records_) {
        if (record.borrowerId() != borrowerId) {
            continue;
        }
        if (record.isReturned()) {
            total += record.fine();
        } else {
            const Resource* resource = findResource(record.resourceId());
            if (resource != nullptr) {
                total += record.estimatedFine(*resource, today_);
            }
        }
    }
    return total;
}

bool Library::borrowResource(Borrower* borrower, Resource* resource,
                             std::string& message) {
    if (borrower == nullptr || resource == nullptr) {
        message = "借阅人或资源不存在。";
        return false;
    }
    if (resource->available() <= 0) {
        message = "该资源已全部借出，暂时无法借阅。";
        return false;
    }
    const int current = borrowedCountOf(borrower->id());
    if (!borrower->canBorrowMore(current)) {
        std::ostringstream out;
        out << "已达到借阅上限（" << borrower->maxBorrow() << " 本），请先归还。";
        message = out.str();
        return false;
    }
    for (const BorrowRecord& record : records_) {
        if (!record.isReturned() && record.borrowerId() == borrower->id() &&
            record.resourceId() == resource->id()) {
            message = "你已经借过这本资源，请先归还再借。";
            return false;
        }
    }
    if (!resource->borrowOne()) {
        message = "借阅失败：库存不足。";
        return false;
    }
    const int days = resource->maxBorrowDays();
    records_.push_back(BorrowRecord(borrower->id(), resource->id(), today_, days));
    std::ostringstream out;
    out << "借阅成功！《" << resource->title() << "》借期 " << days
        << " 天，应还日期 " << today_.addDays(days).toString() << "。";
    message = out.str();
    return true;
}

bool Library::returnResource(Borrower* borrower, Resource* resource,
                             double& fineAmount, std::string& message) {
    fineAmount = 0.0;
    if (borrower == nullptr || resource == nullptr) {
        message = "借阅人或资源不存在。";
        return false;
    }
    for (BorrowRecord& record : records_) {
        if (record.isReturned() || record.borrowerId() != borrower->id() ||
            record.resourceId() != resource->id()) {
            continue;
        }
        double fine = 0.0;
        record.markReturned(today_, *resource, fine);
        resource->returnOne();
        fineAmount = fine;
        std::ostringstream out;
        out << "归还成功！《" << resource->title() << "》";
        if (fine > 0.0) {
            out << " 已逾期 " << record.overdueDays(today_) << " 天，罚款 "
                << utils::money(fine) << " 元。";
        } else {
            out << " 未逾期，无需罚款。";
        }
        message = out.str();
        return true;
    }
    message = "没有找到这条未归还的借阅记录。";
    return false;
}

// ==================== 借阅记录 ====================

void Library::showRecordsOf(const std::string& borrowerId) const {
    bool any = false;
    for (const BorrowRecord& record : records_) {
        if (record.borrowerId() != borrowerId) {
            continue;
        }
        any = true;
        const Resource* resource = findResource(record.resourceId());
        std::cout << "  " << record.borrowDate() << " 借  "
                  << (resource != nullptr ? resource->title() : record.resourceId())
                  << "  应还:" << record.dueDate()
                  << "  状态:" << stateText(record, today_);
        if (record.isReturned()) {
            std::cout << "  实还:" << record.returnDate()
                      << "  罚款:" << utils::money(record.fine()) << "元";
        } else if (resource != nullptr) {
            std::cout << "  预计罚款:" << utils::money(record.estimatedFine(*resource, today_))
                      << "元";
        }
        std::cout << '\n';
    }
    if (!any) {
        std::cout << "  暂无借阅记录。\n";
    }
}

void Library::showAllRecords() const {
    if (records_.empty()) {
        std::cout << "暂无借阅记录。\n";
        return;
    }
    for (std::size_t i = 0; i < records_.size(); ++i) {
        const BorrowRecord& record = records_[i];
        const Resource* resource = findResource(record.resourceId());
        const Borrower* borrower = findBorrower(record.borrowerId());
        std::cout << i + 1 << ". " << record.borrowerId() << " "
                  << (borrower != nullptr ? borrower->name() : "?") << " 借 "
                  << (resource != nullptr ? resource->title() : record.resourceId())
                  << "  " << record.borrowDate() << " -> " << record.dueDate()
                  << "  " << stateText(record, today_);
        if (record.isReturned()) {
            std::cout << "  罚款:" << utils::money(record.fine()) << "元";
        }
        std::cout << '\n';
    }
}

void Library::showOverdue() const {
    bool any = false;
    for (const BorrowRecord& record : records_) {
        if (record.isReturned()) {
            continue;
        }
        const Resource* resource = findResource(record.resourceId());
        if (resource == nullptr) {
            continue;
        }
        const int days = record.overdueDays(today_);
        if (days <= 0) {
            continue;
        }
        any = true;
        const Borrower* borrower = findBorrower(record.borrowerId());
        std::cout << record.borrowerId() << " "
                  << (borrower != nullptr ? borrower->name() : "?") << " 借 "
                  << resource->title() << " 应还:" << record.dueDate()
                  << " 已逾期 " << days << " 天，罚款 "
                  << utils::money(record.estimatedFine(*resource, today_)) << " 元\n";
    }
    if (!any) {
        std::cout << "当前没有逾期记录。\n";
    }
}

double Library::totalFine() const {
    double total = 0.0;
    for (const BorrowRecord& record : records_) {
        if (record.isReturned()) {
            total += record.fine();
        } else {
            const Resource* resource = findResource(record.resourceId());
            if (resource != nullptr) {
                total += record.estimatedFine(*resource, today_);
            }
        }
    }
    return total;
}

// ==================== 登录与密码 ====================

Role Library::login(const std::string& id, const std::string& password,
                    Borrower*& borrower) {
    borrower = nullptr;
    if (id == "admin") {
        return checkAdminPassword(password) ? ROLE_ADMIN : ROLE_NONE;
    }
    Borrower* found = findBorrower(id);
    if (found == nullptr || !found->checkPassword(password)) {
        return ROLE_NONE;
    }
    borrower = found;
    if (found->typeCode() == 'S') {
        return ROLE_STUDENT;
    }
    if (found->typeCode() == 'T') {
        return ROLE_TEACHER;
    }
    return ROLE_NONE;
}

bool Library::changePassword(const std::string& id, const std::string& oldPassword,
                             const std::string& newPassword) {
    Borrower* borrower = findBorrower(id);
    if (borrower == nullptr || !borrower->checkPassword(oldPassword)) {
        return false;
    }
    if (newPassword.size() < 6) {
        return false;
    }
    borrower->setPassword(newPassword);
    return true;
}

bool Library::checkAdminPassword(const std::string& password) const {
    return adminPassword_ == password;
}

bool Library::changeAdminPassword(const std::string& oldPassword,
                                  const std::string& newPassword) {
    if (!checkAdminPassword(oldPassword) || newPassword.size() < 6) {
        return false;
    }
    adminPassword_ = newPassword;
    return true;
}
