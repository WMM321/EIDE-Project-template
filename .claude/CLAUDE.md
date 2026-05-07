# CLAUDE.md

本文档为 Claude Code (claude.ai/code) 在本项目中工作时提供指导。

## 项目概述

STM32F103C8T6 基础工程模板，适用于快速启动新的嵌入式开发项目。开发环境使用 VS Code + EIDE，硬件调试支持 J-Link 和 ST-Link。

## 编译命令

本项目使用 VS Code 的 EIDE（嵌入式 IDE）扩展：

- **编译**：`Ctrl+Shift+P` → `EIDE: Build Project` 或 `Ctrl+F9`
- **清理**：`Ctrl+Shift+P` → `EIDE: Clean Project` 或 `Ctrl+F10`
- **重新编译**：`Ctrl+Shift+P` → `EIDE: Rebuild Project`

输出文件：
- `build/STM32F103C8/EIDE-Project.axf` (调试符号文件)
- `build/STM32F103C8/EIDE-Project.hex` (烧录文件)

## 调试配置

`.vscode/launch.json` 中提供了两种调试配置：

| 配置 | 调试器 | 说明 |
|------|--------|------|
| J-Link: SWD | J-Link | 推荐，速度快 |
| ST-Link: OpenOCD | ST-Link + OpenOCD | 需要安装 OpenOCD |

启动调试：在 VS Code 中按 `F5`。

## 命令行工具

### Bash 脚本 (推荐，Claude Code 默认环境)

| 脚本 | 功能 |
|------|------|
| `.claude/skills/eide-stm32-dev/scripts/build-flash.sh` | 编译 + 烧录 |
| `.claude/skills/eide-stm32-dev/scripts/clean.sh` | 清理构建文件 |
| `.claude/skills/eide-stm32-dev/scripts/debug.sh` | 启动 GDB 调试 |

### Windows Batch

| 脚本 | 功能 |
|------|------|
| `clean.bat` | 清理编译中间文件 (保留 builder.params) |

> 详细用法见 [命令行编译烧录调试指南](Doc/命令行编译烧录调试指南.md)

## 项目架构

```
├── USER/           # 主程序入口
│   ├── main.c          # 系统初始化、主循环
│   └── stm32f10x_it.c  # 中断处理函数
├── CORE/           # Cortex-M3 内核和启动文件
├── STM32F10x_FWLib/# 标准外设库 (完整版)
├── SYSTEM/         # 系统工具
│   ├── delay/      # SysTick 延时
│   ├── sys/        # 时钟、JTAG 配置
│   └── usart/      # USART1 串口驱动 (支持 printf)
├── HARDWARE/       # 硬件驱动
│   ├── LED/        # LED 驱动
│   └── KEY/        # 按键驱动 (非阻塞状态机)
└── Doc/            # 项目文档
```

## 硬件配置

| 项目 | 参数 |
|------|------|
| MCU | STM32F103C8T6 |
| 内核 | Cortex-M3 |
| Flash | 64KB (0x08000000) |
| RAM | 20KB (0x20000000) |
| 主时钟 | 72MHz |

## 关键硬件引脚映射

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
| SWD | PA13(SWDIO), PA14(SWCLK) | 调试接口 |

## 环境配置

完整配置说明请参阅 [README.md](README.md)。

## 代码规范

- 使用标准外设库 (STDLib) 风格，非 HAL/LL
- `u8` = `uint8_t`，`u16` = `uint16_t` (在 sys.h 中定义)
- 中断处理函数返回 `int` (非标准，为了兼容性)
