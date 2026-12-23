# 校园生活管家系统

C 语言控制台实训项目，使用 Git 进行分阶段版本管理。

## 项目简介

校园生活管家是一个菜单驱动的控制台小程序，整合登录验证、个人信息管理、校园作息查询、每日打卡签到、班级成绩管理、答辩随机抽签、文件数据读写七个功能模块。

当前为初始框架版本，七个功能模块将在后续阶段逐步实现。

## 编译与运行

### MinGW / g++

```bash
g++ lifemanage.cpp -o lifemanage.exe
./lifemanage.exe
```

### MSVC

在「x64 Native Tools Command Prompt for VS」中执行：

```bat
cl /nologo /EHsc /utf-8 lifemanage.cpp
lifemanage.exe
```

也可以在已加载 MSVC 环境的 PowerShell 中编译：

```powershell
cl /nologo /EHsc /utf-8 lifemanage.cpp
.\lifemanage.exe
```

### Dev-C++

打开 `lifemanage.cpp`，按 `F11` 编译并运行。

## 运行说明

程序启动后显示主菜单，输入功能编号进入对应模块，输入 `0` 退出系统。

初始版本中登录与其余功能为空框架，编译后可直接显示菜单。

## 作者

- 姓名：庄恢博
- 学号：2600350235
