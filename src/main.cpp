// main.cpp
// 程序入口：负责界面菜单和对象生成。
// 这里创建 Library 对象，再根据用户选择创建 Book / Magazine / EResource /
// Student / Teacher 对象（用 new），交给 Library 统一管理。

#include <iostream>
#include <string>

#include "Book.h"
#include "EResource.h"
#include "Library.h"
#include "Magazine.h"
#include "Student.h"
#include "Teacher.h"
#include "Utils.h"

namespace {

const char* const kDataDir = "data";

void showTitle(const Library& library) {
    std::cout << "==================================================\n";
    std::cout << "            " << library.name() << "\n";
    std::cout << "   今天：" << library.today()
              << "    资源：" << library.resourceCount() << " 种"
              << "    借阅人：" << library.borrowerCount() << " 人\n";
    std::cout << "==================================================\n";
}

void saveAndReport(const Library& library, const std::string& directory) {
    if (library.saveAll(directory)) {
        std::cout << "数据已保存到 " << directory << " 目录。\n";
    } else {
        std::cout << "保存失败，请检查目录是否可写。\n";
    }
}

// ---------------- 管理员：新增资源 ----------------

void addResourceMenu(Library& library, const std::string& directory) {
    std::cout << "请选择资源类型：1.图书  2.期刊  3.电子资源\n";
    const int type = utils::readInt("类型: ", 1, 3);
    const std::string id = utils::readNonEmptyLine("编号（如 B004）: ");
    if (library.findResource(id) != nullptr) {
        std::cout << "编号已存在，新增失败。\n";
        return;
    }
    const std::string title = utils::readNonEmptyLine("名称: ");
    const std::string publisher = utils::readNonEmptyLine("出版社/来源: ");
    const double price = utils::readDouble("价格: ", 0.0, 100000.0);
    const int stock = utils::readInt("馆藏数量: ", 1, 999);

    Resource* resource = nullptr;
    if (type == 1) {
        const std::string author = utils::readNonEmptyLine("作者: ");
        std::string isbn;
        while (true) {
            isbn = utils::readNonEmptyLine("ISBN（13 位数字）: ");
            if (Book::isValidIsbn(isbn)) {
                break;
            }
            std::cout << "ISBN 必须是 13 位数字，请重新输入。\n";
        }
        resource = new Book(id, title, publisher, price, stock, author, isbn);
    } else if (type == 2) {
        const int issue = utils::readInt("期号: ", 1, 999);
        const int month = utils::readInt("月份: ", 1, 12);
        resource = new Magazine(id, title, publisher, price, stock, issue, month);
    } else {
        const std::string url = utils::readNonEmptyLine("访问地址: ");
        const double sizeMB = utils::readDouble("大小(MB): ", 0.0, 100000.0);
        resource = new EResource(id, title, publisher, price, stock, url, sizeMB);
    }

    if (library.addResource(resource)) {
        std::cout << "新增成功。\n";
        saveAndReport(library, directory);
    } else {
        delete resource;
        std::cout << "新增失败。\n";
    }
}

// ---------------- 管理员：新增借阅人 ----------------

void addBorrowerMenu(Library& library, const std::string& directory) {
    std::cout << "请选择借阅人类型：1.学生  2.教师\n";
    const int type = utils::readInt("类型: ", 1, 2);
    const std::string id = utils::readNonEmptyLine("学号/工号: ");
    if (library.findBorrower(id) != nullptr) {
        std::cout << "该学号/工号已存在，新增失败。\n";
        return;
    }
    const std::string name = utils::readNonEmptyLine("姓名: ");
    const std::string department = utils::readNonEmptyLine("院系: ");
    const std::string password = utils::readNonEmptyLine("初始密码（至少 6 位）: ");
    if (password.size() < 6) {
        std::cout << "密码太短，新增失败。\n";
        return;
    }

    Borrower* borrower = nullptr;
    if (type == 1) {
        const int maxBorrow = utils::readInt("最多可借数量: ", 1, 20);
        const std::string className = utils::readNonEmptyLine("班级: ");
        borrower = new Student(id, name, department, password, maxBorrow, className);
    } else {
        const int maxBorrow = utils::readInt("最多可借数量: ", 1, 20);
        const std::string title = utils::readNonEmptyLine("职称: ");
        borrower = new Teacher(id, name, department, password, maxBorrow, title);
    }

    if (library.addBorrower(borrower)) {
        std::cout << "新增成功。\n";
        saveAndReport(library, directory);
    } else {
        delete borrower;
        std::cout << "新增失败。\n";
    }
}

// ---------------- 管理员：会话 ----------------

void adminSession(Library& library, const std::string& directory) {
    while (true) {
        utils::clearScreen();
        showTitle(library);
        std::cout << "---------------- 管理员菜单 ----------------\n";
        std::cout << " 1. 查看全部资源          2. 新增资源\n";
        std::cout << " 3. 删除资源              4. 修改价格\n";
        std::cout << " 5. 增加库存              6. 减少库存\n";
        std::cout << " 7. 按价格排序            8. 统计总价值\n";
        std::cout << " 9. 查看全部借阅人       10. 新增借阅人\n";
        std::cout << "11. 删除借阅人           12. 查看全部借阅记录\n";
        std::cout << "13. 查看逾期与罚款       14. 修改系统日期（演示逾期）\n";
        std::cout << "15. 恢复真实日期         16. 修改管理员密码\n";
        std::cout << "17. 保存数据              0. 注销\n";
        std::cout << "--------------------------------------------\n";

        const int choice = utils::readInt("请选择: ", 0, 17);
        std::cout << '\n';

        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            library.showAllResources();
        } else if (choice == 2) {
            addResourceMenu(library, directory);
        } else if (choice == 3) {
            library.showAllResources();
            const std::string id = utils::readNonEmptyLine("要删除的资源编号（0 取消）: ");
            if (id != "0") {
                if (library.removeResource(id)) {
                    std::cout << "删除成功。\n";
                    saveAndReport(library, directory);
                } else {
                    std::cout << "删除失败：编号不存在，或该资源还有未归还的记录。\n";
                }
            }
        } else if (choice == 4) {
            library.showAllResources();
            const std::string id = utils::readNonEmptyLine("要修改价格的资源编号（0 取消）: ");
            if (id != "0") {
                Resource* resource = library.findResource(id);
                if (resource == nullptr) {
                    std::cout << "编号不存在。\n";
                } else {
                    const double price = utils::readDouble("新价格: ", 0.0, 100000.0);
                    resource->setPrice(price);
                    std::cout << "修改成功。\n";
                    saveAndReport(library, directory);
                }
            }
        } else if (choice == 5) {
            library.showAllResources();
            const std::string id = utils::readNonEmptyLine("要增加库存的资源编号（0 取消）: ");
            if (id != "0") {
                Resource* resource = library.findResource(id);
                if (resource == nullptr) {
                    std::cout << "编号不存在。\n";
                } else {
                    const int count = utils::readInt("增加数量: ", 1, 999);
                    resource->addStock(count);
                    std::cout << "操作成功，现馆藏 " << resource->stock() << " 本。\n";
                    saveAndReport(library, directory);
                }
            }
        } else if (choice == 6) {
            library.showAllResources();
            const std::string id = utils::readNonEmptyLine("要减少库存的资源编号（0 取消）: ");
            if (id != "0") {
                Resource* resource = library.findResource(id);
                if (resource == nullptr) {
                    std::cout << "编号不存在。\n";
                } else {
                    const int count = utils::readInt("减少数量: ", 1, 999);
                    if (resource->reduceStock(count)) {
                        std::cout << "操作成功，现馆藏 " << resource->stock() << " 本。\n";
                        saveAndReport(library, directory);
                    } else {
                        std::cout << "操作失败：减少数量超过了当前可借数量。\n";
                    }
                }
            }
        } else if (choice == 7) {
            if (library.sortResourcesByPrice()) {
                std::cout << "排序完成（价格从低到高）：\n";
            } else {
                std::cout << "资源不足 2 种，无需排序。\n";
            }
            library.showAllResources();
        } else if (choice == 8) {
            std::cout << "馆藏总价值：" << utils::money(library.totalValue()) << " 元\n";
        } else if (choice == 9) {
            library.showAllBorrowers();
        } else if (choice == 10) {
            addBorrowerMenu(library, directory);
        } else if (choice == 11) {
            library.showAllBorrowers();
            const std::string id = utils::readNonEmptyLine("要删除的学号/工号（0 取消）: ");
            if (id != "0") {
                if (library.removeBorrower(id)) {
                    std::cout << "删除成功。\n";
                    saveAndReport(library, directory);
                } else {
                    std::cout << "删除失败：编号不存在，或该读者还有未归还的记录。\n";
                }
            }
        } else if (choice == 12) {
            library.showAllRecords();
        } else if (choice == 13) {
            library.showOverdue();
            std::cout << "全部罚款合计：" << utils::money(library.totalFine()) << " 元\n";
        } else if (choice == 14) {
            std::cout << "当前日期：" << library.today()
                      << "（改日期可用来演示逾期罚款）\n";
            const Date date = utils::readDate("新的日期（如 2026-12-31）: ");
            library.setToday(date);
            std::cout << "系统日期已改为 " << library.today() << "。\n";
        } else if (choice == 15) {
            library.resetToday();
            std::cout << "已恢复真实日期：" << library.today() << "。\n";
        } else if (choice == 16) {
            const std::string oldPassword = utils::readNonEmptyLine("原密码: ");
            const std::string newPassword = utils::readNonEmptyLine("新密码（至少 6 位）: ");
            if (library.changeAdminPassword(oldPassword, newPassword)) {
                std::cout << "密码修改成功。\n";
                saveAndReport(library, directory);
            } else {
                std::cout << "修改失败：原密码错误或新密码太短。\n";
            }
        } else if (choice == 17) {
            saveAndReport(library, directory);
        }
        utils::pause();
    }
}

// ---------------- 读者：会话 ----------------

void readerSession(Library& library, Borrower* borrower, const std::string& directory) {
    while (true) {
        utils::clearScreen();
        showTitle(library);
        std::cout << "读者：" << borrower->name() << "（" << borrower->typeName()
                  << "，编号 " << borrower->id() << "）"
                  << "  已借 " << library.borrowedCountOf(borrower->id())
                  << "/" << borrower->maxBorrow() << " 本\n";
        std::cout << "---------------- 读者菜单 ----------------\n";
        std::cout << " 1. 浏览可借资源          2. 借阅资源\n";
        std::cout << " 3. 归还资源              4. 我的借阅记录\n";
        std::cout << " 5. 我的罚款              6. 修改密码\n";
        std::cout << " 0. 注销\n";
        std::cout << "------------------------------------------\n";

        const int choice = utils::readInt("请选择: ", 0, 6);
        std::cout << '\n';

        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            library.showAvailableResources();
        } else if (choice == 2) {
            library.showAvailableResources();
            const std::string id = utils::readNonEmptyLine("要借的资源编号（0 取消）: ");
            if (id != "0") {
                Resource* resource = library.findResource(id);
                if (resource == nullptr) {
                    std::cout << "编号不存在。\n";
                } else {
                    std::string message;
                    if (library.borrowResource(borrower, resource, message)) {
                        std::cout << message << '\n';
                        saveAndReport(library, directory);
                    } else {
                        std::cout << message << '\n';
                    }
                }
            }
        } else if (choice == 3) {
            std::cout << "你当前未归还的记录：\n";
            library.showRecordsOf(borrower->id());
            const std::string id = utils::readNonEmptyLine("要归还的资源编号（0 取消）: ");
            if (id != "0") {
                Resource* resource = library.findResource(id);
                if (resource == nullptr) {
                    std::cout << "编号不存在。\n";
                } else {
                    double fine = 0.0;
                    std::string message;
                    if (library.returnResource(borrower, resource, fine, message)) {
                        std::cout << message << '\n';
                        saveAndReport(library, directory);
                    } else {
                        std::cout << message << '\n';
                    }
                }
            }
        } else if (choice == 4) {
            library.showRecordsOf(borrower->id());
        } else if (choice == 5) {
            std::cout << "当前应缴罚款合计：" << utils::money(library.totalFineOf(borrower->id()))
                      << " 元（含未还记录的预计罚款）\n";
        } else if (choice == 6) {
            const std::string oldPassword = utils::readNonEmptyLine("原密码: ");
            const std::string newPassword = utils::readNonEmptyLine("新密码（至少 6 位）: ");
            if (library.changePassword(borrower->id(), oldPassword, newPassword)) {
                std::cout << "密码修改成功。\n";
                saveAndReport(library, directory);
            } else {
                std::cout << "修改失败：原密码错误或新密码太短。\n";
            }
        }
        utils::pause();
    }
}

// ---------------- 登录 ----------------

void loginMenu(Library& library, const std::string& directory) {
    std::cout << "请输入账号（管理员账号为 admin，输入 0 返回）\n";
    const std::string id = utils::readLine("账号: ");
    if (id.empty() || id == "0") {
        return;
    }
    const std::string password = utils::readLine("密码: ");
    Borrower* borrower = nullptr;
    const Role role = library.login(id, password, borrower);

    if (role == ROLE_ADMIN) {
        std::cout << "管理员登录成功。\n";
        utils::pause();
        adminSession(library, directory);
    } else if (role == ROLE_STUDENT || role == ROLE_TEACHER) {
        std::cout << "登录成功，欢迎 " << borrower->name() << "！\n";
        utils::pause();
        readerSession(library, borrower, directory);
    } else {
        std::cout << "账号或密码错误，登录失败。\n";
        utils::pause();
    }
}

}  // namespace

int main() {
    utils::initConsole();

    Library library;
    if (!library.loadAll(kDataDir)) {
        std::cout << "未找到数据文件，正在创建默认数据...\n";
        library.initDefaultData();
        library.saveAll(kDataDir);
    }
    std::cout << "数据目录：" << kDataDir << '\n';
    utils::pause();

    while (true) {
        utils::clearScreen();
        showTitle(library);
        std::cout << "------------------ 主菜单 ------------------\n";
        std::cout << " 1. 管理员登录\n";
        std::cout << " 2. 读者登录（学生 / 教师）\n";
        std::cout << " 3. 查看可借资源（无需登录）\n";
        std::cout << " 0. 退出系统\n";
        std::cout << "--------------------------------------------\n";
        std::cout << "提示：管理员 admin/admin123，学生 2023001/123456\n";

        const int choice = utils::readInt("请选择: ", 0, 3);
        if (choice == 0) {
            library.saveAll(kDataDir);
            std::cout << "数据已保存，再见！\n";
            break;
        }
        if (choice == 1 || choice == 2) {
            loginMenu(library, kDataDir);
        } else if (choice == 3) {
            library.showAvailableResources();
            utils::pause();
        }
    }
    return 0;
}
