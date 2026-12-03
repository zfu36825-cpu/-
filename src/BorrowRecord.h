#pragma once

#include <string>

#include "Date.h"

class Resource;  // 依赖（dependency）：只通过引用使用 Resource

// 借阅记录：一条"谁在什么时候借了哪本书、应该什么时候还、实际什么时候还、罚了多少钱"。
// 它直接持有 Date 对象作为成员 → 组合（composition）关系。
class BorrowRecord {
public:
    BorrowRecord();
    BorrowRecord(const std::string& borrowerId, const std::string& resourceId,
                 const Date& borrowDate, int maxBorrowDays);

    const std::string& borrowerId() const { return borrowerId_; }
    const std::string& resourceId() const { return resourceId_; }
    const Date& borrowDate() const { return borrowDate_; }
    const Date& dueDate() const { return dueDate_; }
    const Date& returnDate() const { return returnDate_; }
    bool isReturned() const { return returned_; }
    double fine() const { return fine_; }

    // 计算已逾期天数：未还的按 today 算，已还的按实际归还日期算。
    int overdueDays(const Date& today) const;
    // 依赖：传入 Resource 引用，调用它的 maxBorrowDays()/fine()（多态）。
    double estimatedFine(const Resource& resource, const Date& today) const;

    // 归还：记录归还日期并结算罚款，返回是否成功。
    bool markReturned(const Date& returnDate, const Resource& resource, double& fineAmount);

    std::string toRecord() const;
    static bool fromRecord(const std::string& line, BorrowRecord& record);

private:
    std::string borrowerId_;
    std::string resourceId_;
    Date borrowDate_;
    Date dueDate_;
    Date returnDate_;
    bool returned_;
    double fine_;
};
