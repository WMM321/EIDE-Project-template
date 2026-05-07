# STM32F103C8T6 基础模板使用指南

## 一、项目概述

本项目是 **STM32F103C8T6** 的基础工程模板，适用于快速启动新的嵌入式开发项目。开发环境为 **VS Code + EIDE**，硬件调试支持 **J-Link** 和 **ST-Link**。

### 硬件配置

| 项目 | 参数 |
|------|------|
| MCU | STM32F103C8T6 |
| 内核 | Cortex-M3 |
| Flash | 64KB (0x08000000) |
| RAM | 20KB (0x20000000) |
| 主时钟 | 72MHz |

### 项目结构

```
EIDE-Project/
├── USER/               # 主程序入口
│   ├── main.c              # 系统初始化、主循环
│   ├── stm32f10x_it.c      # 中断处理函数
│   └── system_stm32f10x.c  # 系统配置
├── CORE/               # Cortex-M3 内核和启动文件
│   ├── core_cm3.c/h        # CMSIS 核心支持
│   └── startup_stm32f10x_md.s  # 启动文件 (中密度)
├── STM32F10x_FWLib/   # ST 标准外设库
│   ├── inc/                # 头文件
│   └── src/                # 源文件
├── SYSTEM/             # 系统基础模块
│   ├── delay/              # SysTick 延时
│   ├── sys/                # 时钟配置、位带操作
│   └── usart/              # UART1 (115200)
├── HARDWARE/           # 硬件驱动 (可扩展)
│   └── LED/                # LED + 蜂鸣器
├── APP/                # 应用代码 (业务逻辑)
├── Doc/                # 项目文档
├── .eide/              # EIDE 项目配置
├── .vscode/            # VS Code 配置
├── .pack/              # CMSIS 芯片支持包
├── .cmsis/             # CMSIS 头文件
└── clean.bat           # 清理编译中间文件
```

---

## 二、快速开始

### 2.1 环境要求

| 工具 | 版本/要求 | 说明 |
|------|----------|------|
| VS Code | 最新版 | 代码编辑器 |
| EIDE 扩展 | 3.x | 嵌入式开发环境 |
| ARM GCC | 11.3.1+ | 编译工具链 |
| J-Link 或 ST-Link | - | 硬件调试器 |

### 2.2 安装步骤

#### 1. 安装 VS Code 扩展

在 VS Code 中安装以下扩展：

```
cl.eide                    # EIDE 嵌入式开发环境 (必需)
marus25.cortex-debug       # Cortex 调试支持 (必需)
ms-vscode.vscode-serial-monitor  # 串口监视器 (可选)
```

#### 2. 安装 ARM 工具链

**方式一: 使用 EIDE 自动安装**

EIDE 首次编译时会提示安装工具链，选择自动安装即可。

**方式二: 手动安装**

```bash
# Windows (使用 winget)
winget install Arm.GnuArmEmbeddedToolchain

# 或从官网下载
# https://developer.arm.com/downloads/-arm-gnu-toolchain-downloads
```

安装后将工具链路径配置到 `settings.json`:
```json
"C_Cpp.default.compilerPath": "${env:HOME}/.eide/tools/gcc_arm/bin/arm-none-eabi-gcc.exe"
```

#### 3. 安装调试器驱动

| 调试器 | 驱动来源 |
|--------|----------|
| J-Link | [SEGGER 官网](https://www.segger.com/downloads/jlink/) |
| ST-Link | [ST 官网](https://www.st.com/zh/development-tools/stsw-link009.html) |
| OpenOCD | [openocd.org](http://openocd.org) |

#### 4. 安装 CMSIS 设备包

首次打开项目时，EIDE 会自动下载 STM32F1xx 设备包到 `.pack/` 目录。

### 2.3 编译项目

| 操作 | 快捷键 | 命令 |
|------|--------|------|
| 编译 | `Ctrl+F9` | EIDE: Build Project |
| 清理 | `Ctrl+F10` | EIDE: Clean Project |
| 重新编译 | - | EIDE: Rebuild Project |

**编译输出:**
- AXF: `build/STM32F103C8/EIDE-Project.axf` (调试符号文件)
- HEX: `build/STM32F103C8/EIDE-Project.hex` (烧录文件)

### 2.4 清理编译中间文件

```bash
# Windows 双击运行
clean.bat
```
```bash
# Windows 双击运行
clean.bat
```

**详细说明：** 参见 [命令行编译烧录调试指南.md](命令行编译烧录调试指南.md)

### 2.5 调试项目

按 `F5` 启动调试，支持以下配置：

| 配置名称 | 调试器 | 说明 |
|----------|--------|------|
| J-Link: SWD | J-Link | 推荐，速度快 |
| ST-Link: OpenOCD | ST-Link + OpenOCD | 需要 OpenOCD |

---

## 三、项目配置详解

### 3.1 EIDE 配置 (`.eide/eide.yml`)

核心配置文件，定义项目结构、编译选项、目标芯片。

**关键配置项:**

```yaml
version: "4.1"
name: EIDE-Project            # 项目名称
type: ARM                     # 项目类型
outDir: build                 # 输出目录

targets:
  STM32F103C8:
    cppPreprocessAttrs:
      defineList:             # 预处理宏
        - STM32F10X_MD        # 芯片密度: LD/MD/HD
        - USE_STDPERIPH_DRIVER
      incList:                # 头文件路径
        - USER
        - CORE
        - STM32F10x_FWLib/inc
        - SYSTEM/delay
        - SYSTEM/sys
        - SYSTEM/usart
        - HARDWARE
    toolchain: AC5            # 工具链: AC5 或 GCC
```

### 3.2 工具链选择

| 工具链 | 说明 | 适用场景 |
|--------|------|----------|
| AC5 (Keil) | Keil ARM Compiler 5 | 兼容性好，Keil 用户首选 |
| GCC | ARM GNU Toolchain | 开源免费，跨平台 |

**切换工具链:**
```yaml
toolchain: GCC  # 或 AC5
```

### 3.3 调试配置 (`.vscode/launch.json`)

**J-Link 配置:**
```json
{
    "name": "J-Link: SWD",
    "type": "cortex-debug",
    "servertype": "jlink",
    "interface": "swd",
    "device": "STM32F103C8",
    "runToEntryPoint": "main",
    "loadFiles": ["build/STM32F103C8/EIDE-Project.hex"],
    "symbolFiles": ["build/STM32F103C8/EIDE-Project.axf"]
}
```

**OpenOCD 配置:**
```json
{
    "name": "ST-Link: OpenOCD",
    "type": "cortex-debug",
    "servertype": "openocd",
    "runToEntryPoint": "main",
    "configFiles": [
        "interface/stlink-v2.cfg",
        "target/stm32f1x.cfg"
    ],
    "loadFiles": ["build/STM32F103C8/EIDE-Project.hex"],
    "symbolFiles": ["build/STM32F103C8/EIDE-Project.axf"]
}
```

### 3.4 智能提示配置 (`.vscode/settings.json`)

```json
{
    "C_Cpp.default.configurationProvider": "cl.eide",
    "C_Cpp.default.compilerPath": "${env:HOME}/.eide/tools/gcc_arm/bin/arm-none-eabi-gcc.exe",
    "C_Cpp.default.includePath": [
        "${workspaceFolder}/USER",
        "${workspaceFolder}/HARDWARE",
        "${workspaceFolder}/STM32F10x_FWLib/inc",
        "${workspaceFolder}/CORE"
    ],
    "C_Cpp.default.defines": [
        "USE_STDPERIPH_DRIVER",
        "STM32F10X_MD"
    ],
    "C_Cpp.default.cStandard": "c99"
}
```

---

## 四、扩展项目

### 4.1 添加新的硬件驱动

1. **创建驱动文件**

   ```
   HARDWARE/NEW_DRIVER/
   ├── new_driver.c
   └── new_driver.h
   ```

2. **注册到 EIDE**

   编辑 `.eide/eide.yml`:
   ```yaml
   - name: HARDWARE
     files:
       - path: HARDWARE/NEW_DRIVER/new_driver.c
     folders: []
   ```

3. **添加头文件路径**

   在 `incList` 中添加:
   ```yaml
   incList:
     - HARDWARE/NEW_DRIVER
   ```

4. **引用头文件**

   在 `SYSTEM/sys/sys.h` 中添加:
   ```c
   #include "NEW_DRIVER/new_driver.h"
   ```

### 4.2 更换目标芯片

1. **修改预定义宏**

   ```yaml
   defineList:
     - STM32F10X_HD    # 根据芯片选择: LD/MD/HD/XL
   ```

   | 宏 | Flash 大小 |
   |----|-----------|
   | STM32F10X_LD | ≤32KB |
   | STM32F10X_MD | ≤128KB |
   | STM32F10X_HD | >128KB |

2. **更换启动文件**

   本模板默认包含 `startup_stm32f10x_md.s`（中密度）。
   如需更换芯片密度，从 STM32 标准外设库获取对应启动文件：
   - `startup_stm32f10x_ld.s` - 低密度 (≤32KB Flash)
   - `startup_stm32f10x_md.s` - 中密度 (≤128KB Flash) ← 当前使用
   - `startup_stm32f10x_hd.s` - 高密度 (>128KB Flash)

3. **调整存储布局**

   ```yaml
   storageLayout:
     ROM:
       - mem:
           size: "0x10000"   # Flash 大小
           startAddr: "0x08000000"
     RAM:
       - mem:
           size: "0x5000"    # RAM 大小
           startAddr: "0x20000000"
   ```

### 4.3 修改时钟配置

在 `USER/main.c` 中修改:
```c
Stm32_Clock_Init(9);  // 9倍频: 8MHz * 9 = 72MHz
```

---

## 五、代码规范

### 5.1 类型定义

使用标准库类型:
```c
u8  = uint8_t   // 8位无符号
u16 = uint16_t  // 16位无符号
u32 = uint32_t  // 32位无符号
```

### 5.2 位带操作

使用 51 风格的 GPIO 操作:
```c
LED1 = 1;        // 输出高电平
if (KEY1 == 0)   // 读取输入
```

### 5.3 代码格式化

项目使用 `.clang-format` 配置:
```yaml
BasedOnStyle: Microsoft
IndentWidth: 4
UseTab: Never
BreakBeforeBraces: Linux
```

---

## 六、常见问题

### Q1: 编译报错 "arm-none-eabi-gcc not found"

**解决方案:**
1. 确认 ARM GCC 工具链已安装
2. 检查 `settings.json` 中的 `compilerPath` 路径
3. 重启 VS Code 或重新加载窗口

### Q2: 调试器无法连接

**解决方案:**
1. 确认调试器驱动已安装
2. 检查 SWD 接线 (SWDIO, SWCLK, GND)
3. 确认目标板供电正常
4. 尝试降低调试速度

### Q3: 智能提示不工作

**解决方案:**
1. 确认 EIDE 扩展已启用
2. 执行 `Ctrl+Shift+P` → `Developer: Reload Window`
3. 检查 `configurationProvider` 是否为 `cl.eide`

### Q4: 下载失败 "No device found"

**解决方案:**
1. 检查调试器与目标板的连接
2. 确认芯片未处于低功耗或保护状态
3. 尝试按复位键后重新连接

---

## 七、文件清单

### 必需文件

| 文件 | 说明 |
|------|------|
| `.eide/eide.yml` | EIDE 项目配置 |
| `.vscode/launch.json` | 调试配置 |
| `.vscode/settings.json` | VS Code 设置 |
| `.gitignore` | Git 忽略规则 |
| `.clang-format` | 代码格式配置 |

### 便捷脚本

| 文件 | 说明 |
|------|------|
| `clean.bat` | 清理编译中间文件 (保留 builder.params) |

### 核心源文件

| 目录 | 说明 |
|------|------|
| `USER/main.c` | 程序入口 |
| `SYSTEM/` | 系统基础模块 |
| `CORE/` | 启动文件 |
| `STM32F10x_FWLib/` | 标准外设库 |
| `HARDWARE/LED/` | LED 驱动示例 |
| `Doc/` | 项目文档 |

---

## 八、参考资源

- [EIDE 文档](https://github.com/github0null/eide)
- [Cortex-Debug 文档](https://github.com/Marus/cortex-debug)
- [STM32F103 数据手册](https://www.st.com/zh/microcontrollers-microprocessors/stm32f103.html)
- [ARM CMSIS](https://arm-software.github.io/CMSIS_5/General/html/index.html)
