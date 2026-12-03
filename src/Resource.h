#pragma once

#include <string>

// 资源基类（抽象类）：图书、期刊、电子资源三种资源的公共部分。
class Resource {
public:
    Resource();
    Resource(const std::string& id, const std::string& title,
             const std::string& publisher, double price, int stock);

    // 基类析构函数必须是虚函数：delete 基类指针时才能调用派生类析构函数。
    virtual ~Resource();

    const std::string& id() const { return id_; }
    const std::string& title() const { return title_; }
    const std::string& publisher() const { return publisher_; }
    double price() const { return price_; }
    int stock() const { return stock_; }            // 馆藏总数量
    int borrowed() const { return borrowed_; }      // 当前已借出数量
    int available() const { return stock_ - borrowed_; }  // 当前可借数量

    void setTitle(const std::string& title) { title_ = title; }
    void setPublisher(const std::string& publisher) { publisher_ = publisher; }
    void setPrice(double price);
    void setState(int stock, int borrowed);         // 从文件恢复库存状态

    // 纯虚函数：派生类必须重写，接口统一（依赖倒置原则的体现）。
    virtual void show() const = 0;
    virtual std::string typeName() const = 0;
    virtual char typeCode() const = 0;
    virtual int maxBorrowDays() const = 0;
    virtual double fine(int overdueDays) const = 0;
    virtual std::string toRecord() const = 0;

    // 公共的库存操作：借出一件 / 归还一件 / 增加库存 / 减少库存。
    bool borrowOne();
    bool returnOne();
    bool addStock(int count);
    bool reduceStock(int count);

protected:
    std::string id_;
    std::string title_;
    std::string publisher_;
    double price_;
    int stock_;
    int borrowed_;
};
