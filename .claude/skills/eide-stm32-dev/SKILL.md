---
name: eide-stm32-dev
description: |
  STM32F103C8T6 编译、烧录、调试工具链。
  依赖：EIDE 扩展 (cl.eide)、Cortex-Debug 扩展。
  Use when asked to "编译", "烧录", "调试", "flash", "build", "STM32".
triggers:
  - 编译项目
  - 烧录固件
  - flash to stm32
  - build stm32
  - 调试 stm32
  - 清理构建
allowed-tools:
  - Bash
  - Read
  - Write
  - Edit
  - Glob
  - Grep
---

# EIDE STM32 开发工具链

STM32F103C8T6 项目的编译、烧录、调试自动化工具。

## 依赖环境

| 工具 | 说明 | 安装方式 |
|------|------|----------|
| **EIDE** | Embedded IDE，提供 ARM 编译工具链 | VS Code 扩展 `cl.eide` |
| **Cortex-Debug** | Cortex-M 调试支持 | VS Code 扩展 `marus25.cortex-debug` |
| **J-Link** | SEGGER 调试器 | EIDE 自动安装到 `~/.eide/tools/jlink/` |

## 快速命令

| 功能 | 命令 |
|------|------|
| 编译+烧录 | `./.claude/skills/eide-stm32-dev/scripts/build-flash.sh` |
| 清理构建 | `./.claude/skills/eide-stm32-dev/scripts/clean.sh` |
| 启动调试 | `./.claude/skills/eide-stm32-dev/scripts/debug.sh` |

## 使用方法

### 1. 编译并烧录

```bash
./.claude/skills/eide-stm32-dev/scripts/build-flash.sh
```

**执行流程：**
1. 调用 EIDE `unify_builder` 编译项目
2. 生成 HEX 文件到 `build/STM32F103C8/EIDE-Project.hex`
3. 通过 J-Link SWD 接口烧录到 STM32F103C8

**输出示例：**
```
Program Size: Code=3000 RO-data=336 RW-data=52 ZI-data=1836
RAM: [##                  ] 9.2%      1.8KB/20.0KB
ROM: [#                   ] 5.2%      3.3KB/64.0KB
```

### 2. 清理构建文件

```bash
./.claude/skills/eide-stm32-dev/scripts/clean.sh
```

删除 `build/` 目录下的中间文件（.o, .d, .axf 等），保留配置文件。

### 3. 启动调试会话

```bash
./.claude/skills/eide-stm32-dev/scripts/debug.sh
```

**执行流程：**
1. 启动 J-Link GDB Server (端口 3333)
2. 连接 ARM GDB 客户端
3. 自动在 `main()` 函数设置断点

**常用 GDB 命令：**
| 命令 | 说明 |
|------|------|
| `s` / `step` | 单步进入 |
| `n` / `next` | 单步跳过 |
| `c` / `continue` | 继续运行 |
| `bt` | 查看调用栈 |
| `info reg` | 查看寄存器 |
| `quit` | 退出调试 |

## 工具路径

脚本会自动查找以下工具：

| 工具 | 路径 |
|------|------|
| unify_builder | `~/.vscode/extensions/cl.eide-*/res/tools/win32/unify_builder/` |
| JLink.exe | `~/.eide/tools/jlink/JLink.exe` |
| JLinkGDBServerCL.exe | `~/.eide/tools/jlink/JLinkGDBServerCL.exe` |
| arm-none-eabi-gdb.exe | `~/.eide/tools/gcc_arm/bin/` |

## 前置条件

首次使用需要：

1. **在 VS Code 中编译一次** - 生成 `builder.params` 文件
   - 按 `Ctrl+F9` 或运行 `EIDE: Build Project`

2. **连接 J-Link 调试器**
   - SWD 接线：SWDIO, SWCLK, GND
   - 目标板供电正常 (3.3V)

## 故障排除

### builder.params 不存在

```
[错误] 未找到 builder.params 文件
```

**解决方案：** 在 VS Code 中按 `Ctrl+F9` 编译一次项目。

### J-Link 连接失败

```
[错误] 未找到 J-Link
```

**解决方案：**
1. 确认 J-Link 驱动已安装
2. 检查 SWD 接线
3. 确认目标板供电正常

### 编译错误

编译输出会显示错误位置：

```
".\USER\main.c", line 23: Error: #65: expected a ";"
```

根据文件名和行号修复后重新编译。

## 相关文档

- [命令行编译烧录调试指南](../../Doc/命令行编译烧录调试指南.md)
- [调试笔记-Bash脚本适配](../../Doc/调试笔记-Bash脚本适配.md)
