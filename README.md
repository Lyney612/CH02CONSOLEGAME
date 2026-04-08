# 控制台贪吃蛇游戏 (C++ 现代工程化架构实践)

基于 C++17 与 CMake 构建的控制台贪吃蛇游戏;
在 V1.0 的基础之上，本项目引入了领域驱动设计 (DDD)、有限状态机 (FSM) 与基于高精度时钟的时间系统，彻底实现了渲染、输入与物理逻辑的频率解耦。

## 🌟 核心引擎特性

* **领域驱动的多文件解耦 (DDD)**：废弃单文件与扁平化结构，按核心生命周期 (`core`)、系统服务 (`systems`)、玩法逻辑 (`gameplay`) 与持久化 (`persistence`) 构建清晰的工程目录。
* **双缓冲防闪烁渲染 (Double Buffering)**：摒弃高开销的 `system("cls")`，使用 `std::string` 在内存中构建帧缓冲，实现 100FPS 极高帧率下的零闪烁输出。
* **高频输入与逻辑解耦 (Input Decoupling)**：引入 `<chrono>` 构建时间累加器，脱离 `Sleep()` 阻塞。输入侦测跑在主循环最高频，实现零延迟按键响应；物理逻辑则根据时间步长（Tick）稳步更新。
* **最新合法输入覆盖策略**：维护实体双重状态（物理朝向与意图朝向），并在 `Snake` 实体内部构建严格的正交校验（防 180 度反转），彻底消除了手速过快导致的“首尾穿透自杀” Bug。
* **有限状态机管理 (FSM)**：构建 5 态隔离引擎 (`MENU`, `RUNNING`, `PAUSED`, `GAME_OVER`, `EXIT`)。不仅实现了严谨的按键权限阻断，更将“死亡结算”无缝融合进帧渲染管线中。
* **平滑动态加速 (Dynamic Difficulty Adjustment)**：随着分数的增加，系统动态降低逻辑 Tick 间隔，使得蛇的移动速度平滑变快。
* **文件级持久化 (Serialization)**：支持在暂停状态下对游戏内各类实体属性进行序列化存档与反序列化读档。

## 📁 架构概览

```text
SnakeGame/
├── core/
│   ├── GameLoop.h / GameLoop.cpp       # 生命周期主循环
│   └── StateMachine.h / StateMachine.cpp # 有限状态机
├── systems/
│   ├── Input.h / Input.cpp             # 硬件中断与权限隔离
│   ├── Renderer.h / Renderer.cpp       # 字符矩阵双缓冲渲染
│   └── TimeSystem.h / TimeSystem.cpp   # 高精度时钟与动态加速
├── gameplay/
│   ├── Snake.h / Snake.cpp             # 蛇身链表与防错逻辑
│   ├── Food.h / Food.cpp               # 随机生成实体
│   └── Point.h                         # 基础坐标数据结构
├── persistence/
│   └── SaveSystem.h / SaveSystem.cpp   # 持久化存储
├── CMakeLists.txt                      # 跨目录构建脚本
├── README.md
└── main.cpp                            # 极简程序入口

本项目采用 CMake 标准化构建。请在支持 C++17 的编译环境下执行：
mkdir build
cd build
cmake ..
make        # Linux/macOS
# 或使用 VSCode 的 CMake Tools 扩展直接点击 Build 编译

游戏操作说明：

启动游戏后处于 MENU 菜单，按 [Enter] 开始游戏，或按 [L] 直接读取存档。
游戏中：使用 [W][A][S][D] 控制方向。
按下 [P] 暂停游戏，暂停后可按 [K] 存档，再次按 [P] 恢复。
任何时候按下 [X]，或在死亡结算后按下 [X] / [Enter] 可优雅退出程序。