#!/usr/bin/env python3
"""
STM32F103C8T6 串口监视器
支持自动复位设备并捕获启动输出

用法:
  python serial_monitor.py              # 列出可用串口
  python serial_monitor.py COM8         # 连接并监视
  python serial_monitor.py COM8 115200  # 指定波特率
  python serial_monitor.py COM8 -r      # 连接后自动复位设备
"""

import sys
import serial
import serial.tools.list_ports
from datetime import datetime
import subprocess
import os

def list_ports():
    """列出所有可用串口"""
    print("=" * 50)
    print("  可用串口")
    print("=" * 50)
    ports = serial.tools.list_ports.comports()
    for i, port in enumerate(ports, 1):
        print(f"  {i}. {port.device}")
        print(f"     描述: {port.description}")
        if port.hwid:
            print(f"     HWID: {port.hwid}")
    print()
    return [p.device for p in ports]

def reset_device():
    """通过 J-Link 复位 STM32"""
    jlink_path = os.path.expanduser("~/.eide/tools/jlink/JLink.exe")
    if not os.path.exists(jlink_path):
        print("[警告] 未找到 J-Link，跳过复位")
        return False

    cmd_file = os.path.join(os.path.dirname(__file__), "reset_cmd.jlink")
    with open(cmd_file, 'w') as f:
        f.write("r\ngo\nexit\n")

    try:
        result = subprocess.run([
            jlink_path,
            "-device", "STM32F103C8",
            "-if", "SWD",
            "-speed", "4000",
            "-autoconnect", "1",
            "-CommandFile", cmd_file
        ], capture_output=True, timeout=10, text=True)

        if "O.K." in result.stdout:
            print("[复位] 设备已复位")
            return True
    except Exception as e:
        print(f"[错误] 复位失败: {e}")

    return False

def monitor(port_name, baudrate=115200, auto_reset=False, timeout=30):
    """监视串口数据"""
    try:
        ser = serial.Serial(port_name, baudrate, timeout=0.1)
        print(f"[连接] {port_name} @ {baudrate} baud")
        ser.reset_input_buffer()

        if auto_reset:
            reset_device()

        print("-" * 50)
        print("按 Ctrl+C 退出")
        print("-" * 50)

        while True:
            if ser.in_waiting > 0:
                data = ser.read(ser.in_waiting)
                try:
                    text = data.decode('utf-8', errors='replace')
                except:
                    text = data.decode('gbk', errors='replace')

                ts = datetime.now().strftime('%H:%M:%S.%f')[:-3]
                for line in text.split('\n'):
                    if line.strip():
                        # 处理不可打印字符
                        clean_line = ''.join(c if c.isprintable() or c in '\t' else '�' for c in line.rstrip())
                        print(f"[{ts}] {clean_line}")

    except serial.SerialException as e:
        print(f"[错误] 串口: {e}")
    except KeyboardInterrupt:
        print("\n[断开] 连接已关闭")
    finally:
        if 'ser' in locals() and ser.is_open:
            ser.close()

if __name__ == "__main__":
    args = sys.argv[1:]

    if not args:
        list_ports()
        print("用法: python serial_monitor.py <COM端口> [波特率] [-r]")
        print("  -r  连接后自动复位设备")
        print()
        print("示例:")
        print("  python serial_monitor.py COM8")
        print("  python serial_monitor.py COM8 115200 -r")
        sys.exit(0)

    port = args[0]
    baudrate = 115200
    auto_reset = False

    for arg in args[1:]:
        if arg == '-r':
            auto_reset = True
        elif arg.isdigit():
            baudrate = int(arg)

    monitor(port, baudrate, auto_reset)
