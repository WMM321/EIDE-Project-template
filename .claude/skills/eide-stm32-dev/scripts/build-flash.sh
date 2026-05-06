#!/bin/bash
# STM32F103C8T6 编译烧录脚本 (Bash 版本)

set -e

echo "========================================"
echo "  STM32F103C8T6 编译烧录脚本"
echo "========================================"
echo

# 设置路径 (脚本位于 .claude/skills/eide-stm32-dev/scripts/)
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../../../.." && pwd)"
BUILD_PARAMS="$PROJECT_ROOT/build/STM32F103C8/builder.params"
HEX_FILE="$PROJECT_ROOT/build/STM32F103C8/EIDE-Project.hex"

# 查找 EIDE unify_builder
USER_PROFILE="/c/Users/$USERNAME"
UNIFY_BUILDER=""
for dir in "$USER_PROFILE/.vscode/extensions/cl.eide-"*/; do
    if [ -f "$dir/res/tools/win32/unify_builder/unify_builder.exe" ]; then
        UNIFY_BUILDER="$dir/res/tools/win32/unify_builder/unify_builder.exe"
        break
    fi
done

# 查找 J-Link
JLINK="$USER_PROFILE/.eide/tools/jlink/JLink.exe"

# 检查构建参数文件
if [ ! -f "$BUILD_PARAMS" ]; then
    echo "[错误] 未找到 builder.params 文件"
    echo "       请先在 VS Code 中编译一次项目 (Ctrl+F9)"
    exit 1
fi

# 检查 unify_builder
if [ ! -f "$UNIFY_BUILDER" ]; then
    echo "[错误] 未找到 EIDE unify_builder"
    echo "       请确认 EIDE 扩展已安装"
    exit 1
fi

# 检查 J-Link
if [ ! -f "$JLINK" ]; then
    echo "[错误] 未找到 J-Link"
    echo "       请确认 J-Link 已安装到 ~/.eide/tools/jlink/"
    exit 1
fi

echo "[步骤 1/2] 编译项目..."
echo

"$UNIFY_BUILDER" -p "$BUILD_PARAMS" --rebuild

echo
echo "[步骤 2/2] 烧录固件..."
echo

# 创建临时 J-Link 命令文件
JLINK_CMD="$PROJECT_ROOT/build/STM32F103C8/flash_cmd.jlink"

# 转换为 Windows 风格路径 (J-Link 需要)
HEX_FILE_WIN=$(echo "$HEX_FILE" | sed 's|^/\([a-z]\)/|\U\1:/|' | sed 's|/|\\|g')

{
    echo "r"
    echo "halt"
    echo "loadfile \"$HEX_FILE_WIN\""
    echo "r"
    echo "go"
    echo "exit"
} > "$JLINK_CMD"

"$JLINK" -device STM32F103C8 -if SWD -speed 4000 -autoconnect 1 -CommandFile "$JLINK_CMD"

echo
echo "========================================"
echo "  编译烧录完成！"
echo "========================================"
