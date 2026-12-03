# 图书管理系统（Library Management System）

基于 **C++17** 的图书管理系统控制台程序，使用 Visual Studio 开发。

## 功能

**管理员**
- 图书资源管理：新增 / 删除 / 查询图书、杂志、电子资源
- 借阅人管理：新增 / 删除 / 修改 / 查询借阅人
- 查看全部资源与借阅记录

**普通用户**
- 借阅资源、归还资源
- 查看个人借阅清单
- 修改登录密码

## 项目结构

```
Library sestem.cpp          程序入口，主菜单
Library.h / Library.cpp     核心管理类：资源、借阅人、借阅记录的统一调度与持久化
UserManager.h / .cpp        账号管理：注册、登录、改密、角色判定
Resource.h / .cpp           资源抽象基类
LibraryBook.h / .cpp        图书（继承 Resource）
Magazine.h / .cpp           杂志（继承 Resource）
ElectronicResource.h / .cpp 电子资源（继承 Resource）
Borrower.h / .cpp           借阅人基类
Student.h / .cpp            学生（继承 Borrower）
Teacher.h / .cpp            教师（继承 Borrower）
library_data.txt            运行时数据（资源、借阅人、借阅记录）
users.txt                   运行时数据（账号）
```

## 编译与运行

1. 双击 `Library sestem.slnx` 用 Visual Studio 打开
2. 选择 `x64` 配置，按 `F5` 生成并运行

## 默认账号

| 用户名 | 密码 | 角色 |
|---|---|---|
| admin | 123456 | 管理员 |
| user  | 123456 | 普通用户 |

## 说明

- 源文件统一使用 **UTF-8 (带 BOM)** 编码，Visual Studio 可直接正确识别中文注释。
- 程序通过 `SetConsoleCP(936)` 将控制台设为 GBK，因此 `library_data.txt` / `users.txt` 保持 GBK 编码以保持读写一致。
- 运行时数据会在退出时自动写回上述两个 txt 文件。