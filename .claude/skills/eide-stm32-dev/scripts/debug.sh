#!/bin/bash
# STM32F103C8T6 调试脚本 (Bash 版本)

set -e

echo "========================================"
echo "  STM32F103C8T6 命令行调试"
echo "========================================"
echo

# 设置路径 (脚本位于 .claude/skills/eide-stm32-dev/scripts/)
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../../../.." && pwd)"
USER_PROFILE="/c/Users/$USERNAME"

# 查找工具
JLINK_GDB_SERVER="$USER_PROFILE/.eide/tools/jlink/JLinkGDBServerCL.exe"
ARM_GDB="$USER_PROFILE/.eide/tools/gcc_arm/bin/arm-none-eabi-gdb.exe"
ELF_FILE="$PROJECT_ROOT/build/STM32F103C8/EIDE-Project.axf"

# 检查工具
if [ ! -f "$JLINK_GDB_SERVER" ]; then
    echo "[错误] 未找到 J-Link GDB Server"
    exit 1
fi

if [ ! -f "$ARM_GDB" ]; then
    echo "[错误] 未找到 ARM GDB"
    exit 1
fi

if [ ! -f "$ELF_FILE" ]; then
    echo "[错误] 未找到 ELF 文件，请先编译项目"
    exit 1
fi

# 创建 GDB 初始化脚本
GDB_INIT="$PROJECT_ROOT/debug.gdb"
cat > "$GDB_INIT" << EOF
target remote localhost:3333
monitor reset
monitor halt
file $ELF_FILE
load
break main
continue
echo \\n===== 调试会话已启动 =====\\n
echo 可用命令:\\n
echo   s/step     - 单步进入\\n
echo   n/next     - 单步跳过\\n
echo   c/continue - 继续运行\\n
echo   bt         - 查看调用栈\\n
echo   info reg   - 查看寄存器\\n
echo   quit       - 退出调试\\n
EOF

echo "[步骤 1/2] 启动 J-Link GDB Server..."
echo

# 在后台启动 GDB Server
"$JLINK_GDB_SERVER" -if SWD -device STM32F103C8 -speed 4000 -port 3333 -swoport 3334 -telnetport 3335 &
GDB_PID=$!

# 等待 GDB Server 启动
sleep 2

echo
echo "[步骤 2/2] 启动 GDB 调试..."
echo

# 启动 GDB
"$ARM_GDB" -q -x "$GDB_INIT"

# 清理
kill $GDB_PID 2>/dev/null || true
