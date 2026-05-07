# STM32F103 EIDE 开发模板
[![zread](https://img.shields.io/badge/Ask_Zread-_.svg?style=for-the-badge&color=00b0aa&labelColor=000000&logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPHN2ZyB3aWR0aD0iMTYiIGhlaWdodD0iMTYiIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0ibm9uZSIgeG1sbnM9Imh0dHA6Ly93d3cudzMub3JnLzIwMDAvc3ZnIj4KPHBhdGggZD0iTTQuOTYxNTYgMS42MDAxSDIuMjQxNTZDMS44ODgxIDEuNjAwMSAxLjYwMTU2IDEuODg2NjQgMS42MDE1NiAyLjI0MDFWNC45NjAxQzEuNjAxNTYgNS4zMTM1NiAxLjg4ODEgNS42MDAxIDIuMjQxNTYgNS42MDAxSDQuOTYxNTZDNS4zMTUwMiA1LjYwMDEgNS42MDE1NiA1LjMxMzU2IDUuNjAxNTYgNC45NjAxVjIuMjQwMUM1LjYwMTU2IDEuODg2NjQgNS4zMTUwMiAxLjYwMDEgNC45NjE1NiAxLjYwMDFaIiBmaWxsPSIjZmZmIi8%2BCjxwYXRoIGQ9Ik00Ljk2MTU2IDEwLjM5OTlIMi4yNDE1NkMxLjg4ODEgMTAuMzk5OSAxLjYwMTU2IDEwLjY4NjQgMS42MDE1NiAxMS4wMzk5VjEzLjc1OTlDMS42MDE1NiAxNC4xMTM0IDEuODg4MSAxNC4zOTk5IDIuMjQxNTYgMTQuMzk5OUg0Ljk2MTU2QzUuMzE1MDIgMTQuMzk5OSA1LjYwMTU2IDE0LjExMzQgNS42MDE1NiAxMy43NTk5VjExLjAzOTlDNS42MDE1NiAxMC42ODY0IDUuMzE1MDIgMTAuMzk5OSA0Ljk2MTU2IDEwLjM5OTlaIiBmaWxsPSIjZmZmIi8%2BCjxwYXRoIGQ9Ik0xMy43NTg0IDEuNjAwMUgxMS4wMzg0QzEwLjY4NSAxLjYwMDEgMTAuMzk4NCAxLjg4NjY0IDEwLjM5ODQgMi4yNDAxVjQuOTYwMUMxMC4zOTg0IDUuMzEzNTYgMTAuNjg1IDUuNjAwMSAxMS4wMzg0IDUuNjAwMUgxMy43NTg0QzE0LjExMTkgNS42MDAxIDE0LjM5ODQgNS4zMTM1NiAxNC4zOTg0IDQuOTYwMVYyLjI0MDFDMTQuMzk4NCAxLjg4NjY0IDE0LjExMTkgMS42MDAxIDEzLjc1ODQgMS42MDAxWiIgZmlsbD0iI2ZmZiIvPgo8cGF0aCBkPSJNNCAxMkwxMiA0TDQgMTJaIiBmaWxsPSIjZmZmIi8%2BCjxwYXRoIGQ9Ik00IDEyTDEyIDQiIHN0cm9rZT0iI2ZmZiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8L3N2Zz4K&logoColor=ffffff)](https://zread.ai/WMM321/EIDE-Project-template)

基于 STM32F103C8T6 的 EIDE 工程模板，集成 LED/按键驱动和 Claude Code 自动化工作流。

> 本项目采用 Skills 驱动的自动化方案，通过 Claude Code 调用预定义脚本实现编译烧录调试自动化。未来可扩展为真正的 Agent 架构。

## 项目概述

这是一个标准化的 STM32F103C8T6 EIDE 工程模板，仅保留最核心的驱动：
- **LED 驱动**：5 个 LED 指示灯
- **按键驱动**：4 个按键非阻塞状态机
- **串口驱动**：USART1 用于 printf 调试输出
- **系统层**：SysTick 延时、时钟配置、位带操作

完整 STM32 标准外设库已包含在 `STM32F10x_FWLib/` 中，按需在 `stm32f10x_conf.h` 中启用。

---

## 硬件规格

| 项目 | 参数 |
|------|------|
| MCU | STM32F103C8T6 (Cortex-M3) |
| Flash | 64KB |
| RAM | 20KB |
| 主时钟 | 72MHz |
| 调试接口 | SWD (PA13, PA14) |

---

## 关键引脚映射

| 外设 | 引脚 | 说明 |
|------|------|------|
| LED0 | PC13 | 板载 LED |
| LED1 | PB3 | D1 |
| LED2 | PA15 | D2 |
| LED3 | PA12 | D3 |
| LED4 | PA11 | D4 |
| KEY1 | PA5 | 按键 1 |
| KEY2 | PA4 | 按键 2 |
| KEY3 | PA0 | 按键 3 |
| KEY4 | PB9 | 按键 4 |

---

## 环境配置

### 必需软件

1. **VS Code** (https://code.visualstudio.com/)
2. **EIDE 扩展** (VS Code Marketplace 搜索 "EIDE")
   - EIDE 是专为 STM32 等嵌入式开发设计的 IDE
   - 自动处理编译、烧录、调试

### 可选工具

1. **J-Link 驱动** (https://www.segger.com/downloads/jlink/)
   - 推荐调试器，速度快、稳定性好
   - Windows/macOS/Linux 支持

2. **ST-Link 驱动 + OpenOCD**
   - 备选调试方案
   - Windows: 安装 STSW-LINK009
   - Linux: `sudo apt install stlink-tools openocd`

---

## 快速开始

### 1. 编译项目

**VS Code 图形界面**:
```
Ctrl+Shift+P → EIDE: Build Project
或 Ctrl+F9
```

**命令行** (Bash/WSL):
```bash
# 编译项目
./.claude/skills/eide-stm32-dev/scripts/build.sh

# 清理构建文件
./.claude/skills/eide-stm32-dev/scripts/clean.sh
```

### 2. 烧录程序

**J-Link 烧录**:
```bash
./.claude/skills/eide-stm32-dev/scripts/build-flash.sh
```

**ST-Link 烧录**:
```bash
# 需要先安装 OpenOCD
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program build/STM32F103C8/EIDE-Project.hex verify reset exit"
```

### 3. 调试

**VS Code 调试**:
```
按 F5 启动调试
```

选择调试配置：
- **J-Link: SWD** (推荐)
- **ST-Link: OpenOCD**

---

## AI 自动化开发工作流

本模板集成了 **Claude Code** AI 助手，支持自然语言驱动的编译、烧录、调试工作流。

### 前置条件

1. 安装 [Claude Code](https://claude.ai/code) CLI 或 VS Code 扩展
2. 首次使用需在 VS Code 中编译一次（生成 `builder.params`）

### 使用方式

在项目根目录启动 Claude Code，使用自然语言交互：

```
> 编译项目
> 烧录固件到 STM32
> 清理构建文件
> 启动调试
```

### 可用命令

| 功能 | 自然语言示例 | 脚本命令 |
|------|-------------|----------|
| 编译+烧录 | "编译并烧录" | `./.claude/skills/eide-stm32-dev/scripts/build-flash.sh` |
| 清理构建 | "清理项目" | `./.claude/skills/eide-stm32-dev/scripts/clean.sh` |
| 启动调试 | "调试 STM32" | `./.claude/skills/eide-stm32-dev/scripts/debug.sh` |

### 工作流程示例

```
$ claude

> 帮我编译并烧录这个项目

[Claude Code 自动执行]
1. 调用 EIDE unify_builder 编译
2. 生成 HEX 文件
3. 通过 J-Link SWD 烧录

[输出]
========================================
  编译烧录完成！
========================================
Program Size: Code=3000 RO-data=336 RW-data=52 ZI-data=1836
RAM: 9.2% (1.8KB/20.0KB)
ROM: 5.2% (3.3KB/64.0KB)
```

### 技能文件结构

```
.claude/
├── CLAUDE.md                    # AI 助手项目指令
└── skills/
    └── eide-stm32-dev/
        ├── SKILL.md             # 技能定义和使用说明
        └── scripts/
            ├── build-flash.sh   # 编译+烧录脚本
            ├── clean.sh         # 清理脚本
            └── debug.sh         # 调试脚本
```

### 自定义扩展

如需添加新的自动化脚本，在 `.claude/skills/eide-stm32-dev/scripts/` 目录下创建新的 `.sh` 文件，并在 `SKILL.md` 中注册触发词。

---

## 项目结构

```
├── USER/              # 用户层
│   ├── main.c         # 主程序入口
│   ├── stm32f10x.h    # 芯片寄存器定义
│   ├── system_stm32f10x.c  # 系统时钟配置
│   └── stm32f10x_it.c # 中断处理
├── CORE/              # 核心层
│   ├── core_cm3.c/h   # Cortex-M3 核心文件
│   └── startup_stm32f10x_md.s  # 启动文件 (中密度)
├── STM32F10x_FWLib/   # STM32 标准外设库 (完整版)
│   ├── inc/           # 头文件
│   └── src/           # 源文件
├── SYSTEM/            # 系统层
│   ├── delay/         # SysTick 延时
│   ├── sys/           # 位带操作、时钟配置
│   └── usart/         # USART1 串口驱动 (支持 printf)
├── HARDWARE/          # 硬件驱动层
│   ├── LED/           # LED 驱动
│   └── KEY/           # 按键驱动
├── Doc/               # 文档
├── .vscode/           # VS Code 配置
└── build/             # 编译输出
```

---

## 驱动使用说明

### LED 驱动

**头文件**: `#include "LED/LED.h"`

**引脚定义**:
```c
#define LED0 PCout(13)  // 板载 LED
#define LED1 PBout(3)   // D1
#define LED2 PAout(15)  // D2
#define LED3 PAout(12)  // D3
#define LED4 PAout(11)  // D4
```

**使用示例**:
```c
LED_Init();        // 初始化
LED0_On();         // 点亮 LED0
LED0_Off();        // 关闭 LED0
LED0_Toggle();     // 切换 LED0 状态
```

### 按键驱动

**头文件**: `#include "KEY/KEY.h"`

**引脚定义**:
```c
#define KEY1_PIN    GPIO_Pin_5   // PA5
#define KEY2_PIN    GPIO_Pin_4   // PA4
#define KEY3_PIN    GPIO_Pin_0   // PA0
#define KEY4_PIN    GPIO_Pin_9   // PB9
```

**返回值**:
```c
#define KEY1_PRESS  0x01
#define KEY2_PRESS  0x02
#define KEY3_PRESS  0x04
#define KEY4_PRESS  0x08
#define KEY_NONE    0x00
```

**使用示例**:
```c
KEY_Init();                    // 初始化
u8 key = KEY_GetPressed();     // 获取按键事件 (边沿触发)

if (key == KEY1_PRESS) {
    // KEY1 被按下
}
```

### 串口驱动 (USART1)

**头文件**: `#include "usart.h"`

**引脚定义**:
- USART1_TX: PA9
- USART1_RX: PA10

**使用示例**:
```c
uart_init(115200);      // 初始化 USART1 (115200bps)
printf("Hello World");  // 使用 printf 输出到串口
```

**串口监视器配置**:
- 波特率: 115200
- 数据位: 8
- 停止位: 1
- 校验: 无

---

## 添加新外设

### 1. 添加 GPIO 设备

**步骤**:
1. 在 `HARDWARE/` 下创建新目录 `MY_DEVICE/`
2. 创建 `my_device.c` 和 `my_device.h`
3. 在 `sys.h` 中添加 `#include "MY_DEVICE/my_device.h"`
4. 在 `stm32f10x_conf.h` 中启用 GPIO (默认已启用)

### 2. 添加其他外设

如需使用 I2C、SPI、ADC 等外设：
1. 恢复对应的外设库文件从 `STM32F10x_FWLib`
2. 在 `stm32f10x_conf.h` 中启用对应外设

---

## 常见问题

### Q: 编译错误 "undefined reference to XXX"
**A**: 检查是否遗漏了源文件添加到工程，或头文件路径是否正确。

### Q: 调试器连接失败
**A**: 
- 检查 J-Link/ST-Link 驱动是否安装
- 确认 SWD 引脚 (PA13/PA14) 未被占用
- 尝试降低调试时钟频率

### Q: LED 不亮
**A**: 
- 确认 LED 引脚定义与硬件匹配
- 检查是否调用了 `LED_Init()`
- 确认是低电平点亮还是高电平点亮

---

## 许可

MIT License - 自由使用、修改、分发

---

## 参考资源

- [STM32F103x Datasheet](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf)
- [STM32F103 Reference Manual](https://www.st.com/resource/en/reference_manual/rm0008.pdf)
- [EIDE 官方文档](https://eide.io/)
