#define SENDER_ID 0x01
#define RECEIVER_ID 0x02
#define TYPE_LED_CONTROL 0x10
#define TYPE_ACK 0x20

const unsigned long ackTimeout = 1000;
const byte maxRetry = 2;

// 当前菜单参数
byte currentLedMask = 0x01;
byte currentSeconds = 3;

// 可以选择的亮灯时间
const byte timeOptions[] = {1, 2, 3, 5, 10};
const byte timeOptionCount = sizeof(timeOptions) / sizeof(timeOptions[0]);
byte timeIndex = 2;  // 默认选择3秒

byte currentFrame[10];
const byte currentLength = 10;

byte retryCount = 0;
bool waitingAck = false;
unsigned long lastSendTime = 0;

// ==================== 函数声明 ====================

void showMenu();
void showCurrentSetting();
void handleMenuInput();

void sendCurrentLedCommand();
void buildLedFrame(byte ledMask, byte seconds);

void handleIncomingAck();
void processAckFrame(byte *frame, byte length);

bool checkCRC16(byte *frame, byte length);
uint16_t calcCRC16(byte *data, byte length);

// ==================== 初始化 ====================

void setup() {
  // Arduino板载USB串口：连接电脑串口监视器
  Serial.begin(9600);

  // Mega的Serial1：D18 TX1、D19 RX1
  // 通过USB-TTL与Proteus COMPIM通信
  Serial1.begin(9600);

  delay(1000);

  Serial.println();
  Serial.println("Reliable UART LED Control System");
  Serial.println("--------------------------------");

  showMenu();
  showCurrentSetting();
}

// ==================== 主循环 ====================

void loop() {
  // 读取电脑串口菜单输入
  handleMenuInput();

  // 从Serial1读取Proteus接收端返回的ACK
  handleIncomingAck();

  // ACK超时重发
  if (waitingAck) {
    if (millis() - lastSendTime >= ackTimeout) {
      if (retryCount < maxRetry) {
        retryCount++;

        Serial1.write(currentFrame, currentLength);
        lastSendTime = millis();

        Serial.print("ACK timeout, retry ");
        Serial.print(retryCount);
        Serial.print("/");
        Serial.println(maxRetry);
      } else {
        waitingAck = false;
        retryCount = 0;

        Serial.println("Send failed: no ACK after 2 retries.");
        Serial.println("You can press S to send again.");
      }
    }
  }
}

// ==================== 串口菜单 ====================

void showMenu() {
  Serial.println();
  Serial.println("========== LED MENU ==========");
  Serial.println("1 : Red");
  Serial.println("2 : Green");
  Serial.println("3 : Blue");
  Serial.println("4 : Red + Green");
  Serial.println("5 : Red + Blue");
  Serial.println("6 : Green + Blue");
  Serial.println("7 : Red + Green + Blue");
  Serial.println("T : Change lighting time");
  Serial.println("S : Send current command");
  Serial.println("M : Show menu");
  Serial.println("==============================");
}

void showCurrentSetting() {
  Serial.println();
  Serial.print("Current color: ");

  switch (currentLedMask) {
    case 0x01:
      Serial.println("Red");
      break;

    case 0x02:
      Serial.println("Green");
      break;

    case 0x04:
      Serial.println("Blue");
      break;

    case 0x03:
      Serial.println("Red + Green");
      break;

    case 0x05:
      Serial.println("Red + Blue");
      break;

    case 0x06:
      Serial.println("Green + Blue");
      break;

    case 0x07:
      Serial.println("Red + Green + Blue");
      break;

    default:
      Serial.println("Unknown");
      break;
  }

  Serial.print("Current time : ");
  Serial.print(currentSeconds);
  Serial.println(" s");

  Serial.println("Press S to send.");
}

void handleMenuInput() {
  while (Serial.available() > 0) {
    char command = Serial.read();

    // 忽略串口监视器发送的回车和换行
    if (command == '\r' || command == '\n' || command == ' ') {
      continue;
    }

    // 兼容大小写
    if (command >= 'a' && command <= 'z') {
      command = command - 'a' + 'A';
    }

    switch (command) {
      case '1':
        currentLedMask = 0x01;
        showCurrentSetting();
        break;

      case '2':
        currentLedMask = 0x02;
        showCurrentSetting();
        break;

      case '3':
        currentLedMask = 0x04;
        showCurrentSetting();
        break;

      case '4':
        currentLedMask = 0x03;
        showCurrentSetting();
        break;

      case '5':
        currentLedMask = 0x05;
        showCurrentSetting();
        break;

      case '6':
        currentLedMask = 0x06;
        showCurrentSetting();
        break;

      case '7':
        currentLedMask = 0x07;
        showCurrentSetting();
        break;

      case 'T':
        timeIndex++;

        if (timeIndex >= timeOptionCount) {
          timeIndex = 0;
        }

        currentSeconds = timeOptions[timeIndex];
        showCurrentSetting();
        break;

      case 'S':
        sendCurrentLedCommand();
        break;

      case 'M':
        showMenu();
        showCurrentSetting();
        break;

      default:
        Serial.print("Unknown command: ");
        Serial.println(command);
        Serial.println("Press M to show menu.");
        break;
    }
  }
}

// ==================== 发送LED控制帧 ====================

void sendCurrentLedCommand() {
  if (waitingAck) {
    Serial.println("Still waiting for ACK. Please wait.");
    return;
  }

  if (currentSeconds == 0) {
    currentSeconds = 1;
  }

  buildLedFrame(currentLedMask, currentSeconds);

  Serial1.write(currentFrame, currentLength);

  waitingAck = true;
  retryCount = 0;
  lastSendTime = millis();

  Serial.println();
  Serial.print("Frame sent: ");

  for (byte i = 0; i < currentLength; i++) {
    if (currentFrame[i] < 0x10) {
      Serial.print("0");
    }

    Serial.print(currentFrame[i], HEX);
    Serial.print(" ");
  }

  Serial.println();
  Serial.println("Waiting for ACK...");
}

void buildLedFrame(byte ledMask, byte seconds) {
  currentFrame[0] = 0xAA;
  currentFrame[1] = 0x55;
  currentFrame[2] = SENDER_ID;
  currentFrame[3] = RECEIVER_ID;
  currentFrame[4] = TYPE_LED_CONTROL;
  currentFrame[5] = 0x02;
  currentFrame[6] = ledMask;
  currentFrame[7] = seconds;

  uint16_t crc = calcCRC16(currentFrame + 2, 6);

  currentFrame[8] = crc & 0xFF;
  currentFrame[9] = (crc >> 8) & 0xFF;
}

// ==================== 接收ACK ====================

void handleIncomingAck() {
  static byte buffer[16];
  static byte index = 0;
  static byte expectedLength = 0;

  while (Serial1.available() > 0) {
    byte b = Serial1.read();

    if (index == 0) {
      if (b == 0xAA) {
        buffer[index++] = b;
      }

      continue;
    }

    if (index == 1) {
      if (b == 0x55) {
        buffer[index++] = b;
      } else if (b == 0xAA) {
        // 如果又遇到AA，把它当作新帧头开始
        buffer[0] = 0xAA;
        index = 1;
      } else {
        index = 0;
      }

      continue;
    }

    if (index >= sizeof(buffer)) {
      index = 0;
      expectedLength = 0;
      continue;
    }

    buffer[index++] = b;

    if (index == 6) {
      byte len = buffer[5];

      expectedLength = 2 + 4 + len + 2;

      if (expectedLength > sizeof(buffer)) {
        index = 0;
        expectedLength = 0;
      }
    }

    if (expectedLength > 0 && index >= expectedLength) {
      processAckFrame(buffer, expectedLength);

      index = 0;
      expectedLength = 0;
    }
  }
}

void processAckFrame(byte *frame, byte length) {
  if (length < 9) {
    Serial.println("Received a short ACK frame.");
    return;
  }

  byte src = frame[2];
  byte dst = frame[3];
  byte type = frame[4];
  byte len = frame[5];

  if (src != RECEIVER_ID) {
    Serial.println("ACK source ID error.");
    return;
  }

  if (dst != SENDER_ID) {
    Serial.println("ACK destination ID error.");
    return;
  }

  if (!checkCRC16(frame, length)) {
    Serial.println("ACK CRC error.");
    return;
  }

  if (type == TYPE_ACK &&
      len == 1 &&
      frame[6] == TYPE_LED_CONTROL) {
    waitingAck = false;
    retryCount = 0;

    Serial.print("ACK received: ");

    for (byte i = 0; i < length; i++) {
      if (frame[i] < 0x10) {
        Serial.print("0");
      }

      Serial.print(frame[i], HEX);
      Serial.print(" ");
    }

    Serial.println();
    Serial.println("Command completed successfully.");
  }
}

// ==================== CRC16 ====================

bool checkCRC16(byte *frame, byte length) {
  if (length < 4) {
    return false;
  }

  uint16_t receivedCRC =
      frame[length - 2] |
      ((uint16_t)frame[length - 1] << 8);

  uint16_t calculatedCRC =
      calcCRC16(frame + 2, length - 4);

  return receivedCRC == calculatedCRC;
}

uint16_t calcCRC16(byte *data, byte length) {
  uint16_t crc = 0xFFFF;

  for (byte i = 0; i < length; i++) {
    crc ^= data[i];

    for (byte j = 0; j < 8; j++) {
      if (crc & 0x0001) {
        crc = (crc >> 1) ^ 0xA001;
      } else {
        crc >>= 1;
      }
    }
  }

  return crc;
} 
