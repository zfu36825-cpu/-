# 图书馆借阅管理系统（C++ 面向对象课程项目）

面向对象程序设计（C++）实验三—实验六综合项目：用类、继承、多态、组合、依赖、STL 与文件流实现一个控制台版图书馆借阅管理系统。

## 功能

- **资源管理**：图书、期刊、电子资源的增加、删除、改价、增减库存、按价格排序、总价值统计
- **借阅人管理**：学生/教师账号的查看、新增、删除；管理员与读者两类登录，支持修改密码
- **借还业务**：借书时检查库存、借阅上限、是否重复借阅；还书时自动结算逾期罚款并恢复库存
- **逾期管理**：按“借出日期 + 该类资源借期”算应还日期，按当前日期算逾期天数与罚款
- **数据持久化**：资源、借阅人、借阅记录、管理员密码分别存入 4 个文本文件，重启后原样恢复

## 编译与运行

### 方式一：Visual Studio

双击 `LibrarySystem.sln`，选择 `x64` + `Debug`，按 `Ctrl+F5` 运行。

> 工程文件使用平台工具集 `v145`（Visual Studio 2026）。若你的 VS 是 2022，右键项目 → 属性 → 常规 → 平台工具集，改成 `v143` 即可。

### 方式二：CMake

```bash
cmake -B build -S .
cmake --build build --config Debug
```

### 方式三：MinGW g++

```bat
build_mingw.bat
```

生成 `build\LibrarySystem.exe`，可直接双击运行。

程序首次运行会自动创建 `data/` 目录并写入默认演示数据；调试工作目录已设为项目根目录，所以数据文件就在项目根下的 `data` 里。

## 默认账号

| 角色 | 账号 | 密码 |
|---|---|---|
| 管理员 | `admin` | `admin123` |
| 学生 | `2023001` | `123456` |
| 教师 | `T001` | `123456` |

## 目录结构

```
LibrarySystem/
├─ src/                    源码（23 个文件，类声明与定义分离）
│  ├─ Date.h/.cpp          日期类：today/fromString/addDays/daysBetween
│  ├─ Resource.h/.cpp      抽象基类：6 个纯虚函数 + 虚析构
│  ├─ Book.h/.cpp          图书（借期 60 天，罚款 0.20 元/天）
│  ├─ Magazine.h/.cpp      期刊（借期 7 天，罚款 0.50 元/天）
│  ├─ EResource.h/.cpp     电子资源（借期 15 天，免罚款）
│  ├─ Borrower.h/.cpp      借阅人抽象基类
│  ├─ Student.h/.cpp       学生（最多借 5 本）
│  ├─ Teacher.h/.cpp       教师（最多借 10 本）
│  ├─ BorrowRecord.h/.cpp  借阅记录（组合 Date，依赖 Resource）
│  ├─ Library.h/.cpp       图书馆：三个 vector 统一管理 + 借还业务 + 存盘
│  ├─ Utils.h/.cpp         控制台/字符串/输入工具
│  └─ main.cpp             菜单与对象创建
├─ data/                   运行时数据（首次运行自动生成）
├─ LibrarySystem.sln
├─ LibrarySystem.vcxproj
├─ CMakeLists.txt
└─ build_mingw.bat
```

## 设计要点

1. **抽象基类 + 纯虚函数**：`Resource` 的 `show()`、`typeName()`、`typeCode()`、`maxBorrowDays()`、`fine()`、`toRecord()` 全部为纯虚，`Library` 只持有 `vector<Resource*>`，新增资源类型不必改任何业务代码。
2. **虚析构**：`virtual ~Resource()`，`delete Resource*` 时先执行派生类析构再执行基类析构。
3. **组合**：`Library` 以成员 `vector<Resource*>` / `vector<Borrower*>` / `vector<BorrowRecord>` 拥有资源、借阅人与记录；`BorrowRecord` 以 `Date` 对象成员表示三个日期。
4. **依赖**：`borrowResource(Borrower*, Resource*, ...)`、`estimatedFine(const Resource&, const Date&)` 只使用基类指针/引用，不拥有对象。
5. **多态序列化**：每行第一个字段是类型码（资源 `B`/`M`/`E`，借阅人 `S`/`T`），读取时按类型码 `new` 出对应派生类，字段之间用 `|` 分隔。

## 说明

本项目为课程作业，代码按“一个类一对 `.h`/`.cpp`”组织，`main.cpp` 只负责菜单与对象创建，业务逻辑集中在 `Library` 中。
