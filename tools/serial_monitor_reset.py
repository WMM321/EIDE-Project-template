#!/usr/bin/env python3
"""
串口监视器 - 带自动复位功能
"""

import sys
import serial
import subprocess
from datetime import datetime

def monitor_with_reset(port_name, baudrate=115200):
    """打开串口，复位设备，然后监视输出"""
    try:
        # 先打开串口
        ser = serial.Serial(port_name, baudrate, timeout=1)
        print(f"已连接: {port_name} @ {baudrate} baud")

        # 清空缓冲区
        ser.reset_input_buffer()

        # 复位设备 (通过 J-Link)
        print("正在复位设备...")
        jlink_cmd = """
r
go
exit
"""
        # 写入临时命令文件
        with open('/tmp/reset.jlink', 'w') as f:
            f.write("r\ngo\nexit\n")

        # 执行复位
        subprocess.run([
            os.path.expanduser("~/.eide/tools/jlink/JLink.exe"),
            "-device", "STM32F103C8",
            "-if", "SWD",
            "-speed", "4000",
            "-autoconnect", "1",
            "-CommandFile", "/tmp/reset.jlink"
        ], capture_output=True, timeout=10)

        print("设备已复位，开始监视...")
        print("-" * 50)

        # 读取数据
        while True:
            if ser.in_waiting > 0:
                data = ser.read(ser.in_waiting)
                try:
                    text = data.decode('utf-8', errors='replace')
                    timestamp = datetime.now().strftime('%H:%M:%S.%f')[:-3]
                    for line in text.split('\n'):
                        if line.strip():
                            print(f"[{timestamp}] {line.rstrip()}")
                except:
                    print(f"[{timestamp}] <binary data: {len(data)} bytes>")

    except serial.SerialException as e:
        print(f"串口错误: {e}")
    except KeyboardInterrupt:
        print("\n已断开连接")
    except Exception as e:
        print(f"错误: {e}")
    finally:
        if 'ser' in locals() and ser.is_open:
            ser.close()

if __name__ == "__main__":
    import os

    if len(sys.argv) < 2:
        print("用法: python serial_monitor_reset.py <COM端口> [波特率]")
        print("示例: python serial_monitor_reset.py COM8 115200")
        sys.exit(0)

    port = sys.argv[1]
    baudrate = int(sys.argv[2]) if len(sys.argv) > 2 else 115200

    monitor_with_reset(port, baudrate)
