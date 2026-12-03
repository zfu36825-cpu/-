#pragma once

#include "Resource.h"

// 电子资源：继承 Resource，增加访问地址和文件大小。
// 借期 15 天，电子资源免罚款（fine 返回 0）。
class EResource : public Resource {
public:
    EResource();
    EResource(const std::string& id, const std::string& title,
              const std::string& publisher, double price, int stock,
              const std::string& url, double sizeMB);

    void show() const override;
    std::string typeName() const override;
    char typeCode() const override;
    int maxBorrowDays() const override;
    double fine(int overdueDays) const override;
    std::string toRecord() const override;

    const std::string& url() const { return url_; }
    double sizeMB() const { return sizeMB_; }

private:
    std::string url_;
    double sizeMB_;
};
