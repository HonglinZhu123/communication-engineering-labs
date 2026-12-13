"""离线检查本仓库 UART_LED.ino 使用的 LED 控制帧和 ACK 帧。"""

import argparse


def crc16(data):
    """按 Arduino 源码中的初值和多项式计算 CRC，并返回整数。"""
    crc = 0xFFFF
    for byte in data:
        crc ^= byte
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def describe_frame(frame):
    """检查一个完整帧，返回其含义。错误通过 ValueError 报告。"""
    if len(frame) < 8:
        raise ValueError("帧太短，至少需要帧头、地址、类型、长度和两字节 CRC。")
    if frame[:2] != bytes.fromhex("AA 55"):
        raise ValueError("帧头应为 AA 55。")

    source, destination, frame_type, length = frame[2:6]
    expected_length = 8 + length
    if len(frame) != expected_length:
        raise ValueError(f"LEN = {length} 时应有 {expected_length} 字节，实际为 {len(frame)}。")

    received_crc = int.from_bytes(frame[-2:], "little")
    expected_crc = crc16(frame[2:-2])
    if received_crc != expected_crc:
        expected_bytes = expected_crc.to_bytes(2, "little").hex(" ").upper()
        actual_bytes = frame[-2:].hex(" ").upper()
        raise ValueError(f"CRC 不符，帧尾应是 {expected_bytes}，实际是 {actual_bytes}。")

    payload = frame[6:-2]
    if frame_type == 0x10:
        if (source, destination) != (0x01, 0x02) or length != 2:
            raise ValueError("LED 控制帧应为 01 → 02，载荷为两字节。")
        led_mask, seconds = payload
        if not 1 <= led_mask <= 7 or seconds == 0:
            raise ValueError("LED 掩码应为 01 至 07，时长不能为零。")
        colors = "、".join(color for bit, color in enumerate(("红", "绿", "蓝"))
                          if led_mask & (1 << bit))
        return f"LED 控制帧校验通过。颜色为{colors}，时长 {seconds} 秒。"
    if frame_type == 0x20:
        if (source, destination) != (0x02, 0x01) or payload != b"\x10":
            raise ValueError("ACK 应为 02 → 01，载荷应为单字节 10。")
        return "ACK 校验通过。接收端确认了一条 LED 控制指令。"
    raise ValueError(f"本示例不使用类型 {frame_type:02X}。")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("hex_bytes", nargs="+", metavar="HEX",
                        help="输入一帧十六进制字节，可带空格")
    args = parser.parse_args()
    try:
        frame = bytes.fromhex(" ".join(args.hex_bytes))
    except ValueError:
        parser.exit(1, "无法读取十六进制字节。请复制字节本身，去掉日志前缀和 0x。\n")
    try:
        print(describe_frame(frame))
    except ValueError as error:
        parser.exit(1, f"{error}\n")


if __name__ == "__main__":
    main()
