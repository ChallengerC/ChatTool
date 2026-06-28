# Repository Guidelines

## 项目结构与模块组织

本仓库是一个基于 C++17、Qt5 Widgets 和 CMake 的桌面聊天工具客户端。当前主要代码位于 `apps/ChatToolClient/`。

- `apps/ChatToolClient/main.cpp`：Qt 应用入口。
- `apps/ChatToolClient/MainWindow.*`：主窗口与登录流程入口。
- `apps/ChatToolClient/GUI/`：界面类，例如 `LoginDialog`、`RegisterDialog`。
- `data/`：运行时资源，目前包含 `loginhead.png`。
- `components/`：预留公共组件目录，适合放可复用模块。
- `samples/`、`tests/`：示例与测试目录，已纳入 CMake 工程。
- `cmake/`：公共 CMake 配置与第三方库接入位置。
- `3rdparty/`：调用的三方库放置的位置。
新增客户端功能优先放在 `apps/ChatToolClient/`；若逻辑可被多个应用复用，再放入 `components/`。

## 构建、测试与开发命令

配置构建目录：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
```

构建客户端：

```sh
cmake --build build
```

构建后运行桌面程序：

```sh
./build/apps/ChatToolClient/ChatToolClient
```

添加测试目标后运行测试：

```sh
ctest --test-dir build
```

本项目要求 CMake 能找到 Qt5 的 Core、Gui、Widgets 组件。

## 编码风格与命名约定

使用 C++17 和 Qt 常见写法。保持现有风格：4 空格缩进，控制语句的大括号独占一行，成员变量使用尾随下划线，例如 `loginBtn_`，槽函数命名类似 `slot_Confirm_Clicked()`。类名使用 PascalCase，文件名与类名保持一致，界面类放在 `GUI/` 下。
函数命名 public 都是采用首字母大写的方式，且命名清晰易懂。私有变量都是小写字母开头，且都有尾随下划线_。
代码的代码函数每个 文件尽量保持在 500-600 行内，多了要考虑对模块进行拆分。
要保持高内聚、低耦合的思想来思考，符合设计模式的八大原则来设计模块。
优先使用 Qt 的父子对象机制管理 `QWidget`、`QTimer` 等对象生命周期。Dialog 类应主要负责界面与交互；网络、认证、持久化等逻辑后续应拆到 service 或 component 类中。

## 测试规范

当前尚未引入具体测试框架，但 `tests/` 已在 CMake 工程中预留。新增测试应放在 `tests/`，并通过 CTest 注册。测试文件按被测模块或行为命名，例如 `AuthServiceTest.cpp`。

修改 UI 后，至少确认项目能构建，相关对话框能打开、校验输入并正常关闭。

## 提交与 Pull Request 规范

现有提交多使用简短中文说明，并常带 emoji 前缀，例如 `🎉` 表示初始化，`💄` 表示 UI 调整。提交信息保持简洁、动作明确，例如 `💄 调整登录界面布局`。

Pull Request 应包含变更摘要、构建/测试结果、关联 issue，以及 UI 变更的截图。若变更依赖特定 Qt 或平台配置，也应在说明中写清楚。

## 安全与配置建议

不要提交凭据、token 或本机专属 Qt 路径。打包资源优先使用 Qt 资源文件 `.qrc`，避免依赖从可执行文件目录推导出的脆弱相对路径。
当有不确定性的内容，不要假装理解，而是要正确的去询问来确认。