# Game Design Document

### 游戏概述（Elevator Pitch）

基于c++和 raylib 库实现的打砖块游戏。

### 游戏机制（Mechanics）

- **玩家控制**：使用左/右键控制挡板。
- **球的行为**：初始随机角度发射，与板反弹时根据碰撞点偏移角度
- **砖块系统**：分为普通/坚硬（加分）/爆炸板，板块概率掉落道具
- **道具系统**：
  - 多球
  - 延长板（一定时间）
  - 慢速（一定时间）
- **得分**：击碎一块板有分数，不同板不同分数。
- **关卡推进**：清空砖块切换关卡，关卡增加砖块个数和球速度。

### 关卡设计（Level Design）

- 关卡结构：行数、列数、砖块布局
- 示例数据（json格式）:

~~~
{
  "level": 1,
  "rows": 5,
  "cols": 10,
  "bricks": [
    {"type": "normal", "hp": 1, "color": "green"},
    ...
  ]
}
~~~

### 用户界面与体验（UI/UX）

- **主菜单**：单人模式，退出。其中单人模式可以选择关卡
- **游戏界面**：上方显示得分，生命数，当前关卡，道具剩余时间
- **暂停/结束弹窗**：继续/重试/返回菜单

### 美术风格（Art）

- **动画需求**：砖块破碎时放射出烟花状粒子，球有彩虹拖尾，道具有光晕

### 技术约束（Technical Specs）

- **引擎/框架**：c++17，raylib。
- **性能设计**：30FPS，800x600窗口
- **依赖库**：json.hpp,raylib

### 开发计划

- 联机模式



# Code Design

**文件结构：**

~~~
Breakout/                         # 项目根目录
│
├── CMakeLists.txt                # 顶层 CMake
├── .gitignore
├── README.md
├── docs/
│   └── 项目设计文档.md
├── src/
│   ├── config/                  # 配置读取
│   │   └── configloader.cpp 
│   ├── particle/                # 粒子效果
│   │   ├── particle.h
│   │   └── particle.cpp
│   ├── powerup/                 #道具系统（采用工厂模式创建）
│   │   ├── powerup.h
│   │   ├── powerup.cpp
│   │   ├── powerupfactory.h
│   │   ├── powerupfactory.cpp
│   │   ├── powerupsystem.h
│   │   └── powerupsystem.cpp
│   ├── ball/					 # 球
│   │   ├── ball.h
│   │   └── ball.cpp
│   ├── brick/					 # 砖块
│   │   ├── brick.h
│   │   └── brick.cpp
│   ├── paddle/					 # 板
│   │   ├── paddle.h
│   │   └── paddle.cpp
│   ├── game/					 # 游戏逻辑
│   │   ├── game.h
│   │   └── game.cpp
│   └── main.cpp
├── data/                         # 游戏数据（不再是 assets，更规范）
│   ├── config/                   # JSON 配置
│   │   ├── config.json
│   │   ├── level_1.json
│   │   └── level_2.json
│   ├── textures/                 # 图片(暂无)
│   ├── sounds/
│   └── fonts/
│
├── tests/                        # 单元测试与集成测试
│   └── CMakeLists.txt
│
├── third_party/                  # 第三方库源码（若不用FetchContent）
│   ├── raylib.h
│   ├── json.hpp
│   └── lib/
│         ├── raylib.dll
│         └── libraylib.a
│
└── builds/                       # 编译输出（自动生成）
~~~

**附加要求：**

- 使用状态机配置游戏状态
- ball、paddle、game等相关配置参数从config.json读取

- 使用工厂模式创建道具，道具配置从config.json读取