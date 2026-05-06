#!/bin/bash
# STM32F103C8T6 清理脚本 (Bash 版本)

set -e

echo "========================================"
echo "  STM32F103C8T6 清理构建文件"
echo "========================================"
echo

# 设置路径 (脚本位于 .claude/skills/eide-stm32-dev/scripts/)
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/../../../.." && pwd)"
BUILD_DIR="$PROJECT_ROOT/build/STM32F103C8"

if [ -d "$BUILD_DIR" ]; then
    # 保留 builder.params 和 commands.jlink
    find "$BUILD_DIR" -type f \( -name "*.o" -o -name "*.d" -o -name "*.axf" -o -name "*.hex" -o -name "*.s19" -o -name "*.bin" -o -name "*.map" -o -name "*.lnp" -o -name "*.lst" \) -delete 2>/dev/null || true
    echo "[完成] 构建中间文件已清理"
else
    echo "[提示] 构建目录不存在"
fi
