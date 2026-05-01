#include <Arduino.h>
#include <string.h>

/* ===================== WiFi (UART0) ===================== */
#define WIFI_SSID        "YOUR_WIFI_SSID"
#define WIFI_PASSWORD    "YOUR_WIFI_PASSWORD"
#define SERVER_IP        "10.77.252.183"
#define SERVER_PORT_STR  "8787"

#define WIFI_UART  Serial   // UART0 給 WiFi
#define RADAR_UART Serial1  // UART1 給 MR60FDA1

/* ===================== Radar packet format ===================== */
#define MAX_PACKET_LEN 128
#define HEADER1 0x53
#define HEADER2 0x59
#define TAIL1   0x54
#define TAIL2   0x43

// Radar commands (照你那份雷達 code)
const byte queryCmd[]       = { 0x53, 0x59, 0x83, 0x80, 0x00, 0x01, 0x0F, 0xBF, 0x54, 0x43 };
const byte enableCmd[]      = { 0x53, 0x59, 0x83, 0x00, 0x00, 0x01, 0x01, 0x31, 0x54, 0x43 };
const byte sensitivityCmd[] = { 0x53, 0x59, 0x83, 0x0D, 0x00, 0x01, 0x02, 0x3F, 0x54, 0x43 }; // sensitivity=2
const byte fallTimeCmd[]    = { 0x53, 0x59, 0x83, 0x0C, 0x00, 0x04, 0x00, 0x00, 0x00, 0x05, 0x44, 0x54, 0x43 };
const byte heightCmd[]      = { 0x53, 0x59, 0x06, 0x02, 0x00, 0x02, 0x01, 0x13, 0xCA, 0x54, 0x43 }; // 2.75m

/* ===================== Prototypes ===================== */
static bool sendToServer(const char* msg);
static String readFromServer();

static void sendRadarCmd(const byte* cmd, int len);
static void processRadarByte(byte data);
static bool isFallPacket(const byte* buf, int len);
static bool isBodyMovementPacket(const byte* buf, int len);

/* ===================== Static variables ===================== */
static unsigned long lastMoveMs = 0;  // 記錄上次身體移動事件的時間
static int lastMoveVal = -1;          // 記錄上次的移動數值

/* ===================== Setup ===================== */
void setup() {
  // WiFi UART0
  WIFI_UART.begin(115200);
  delay(500);

  // Radar UART1
  RADAR_UART.begin(115200);
  delay(500);

  // ===== WiFi init：照你原本 code 的方式（純 print + delay）=====
  WIFI_UART.print("AT+CWJAP=\"" WIFI_SSID "\",\"" WIFI_PASSWORD "\"\r\n");
  delay(5000);

  WIFI_UART.print("AT+CIPSTART=\"TCP\",\"" SERVER_IP "\"," SERVER_PORT_STR "\r\n");
  delay(2000);

  // ===== Radar init：照你那份雷達 code =====
  sendRadarCmd(queryCmd,       (int)sizeof(queryCmd));
  delay(300);
  sendRadarCmd(enableCmd,      (int)sizeof(enableCmd));
  delay(300);
  sendRadarCmd(sensitivityCmd, (int)sizeof(sensitivityCmd));
  delay(300);
  sendRadarCmd(fallTimeCmd,    (int)sizeof(fallTimeCmd));
  delay(300);
  sendRadarCmd(heightCmd,      (int)sizeof(heightCmd));
  delay(300);
}

/* ===================== Loop ===================== */
void loop() {
  // 雷達一直收，避免漏包
  while (RADAR_UART.available() > 0) {
    byte b = (byte)RADAR_UART.read();
    processRadarByte(b);
  }

  // 伺服器回傳可選：你要就留著
  (void)readFromServer();
}

/* ===================== Send to server (沿用你那份 WiFi code 邏輯) ===================== */
static bool sendToServer(const char* msg) {
  if (msg == NULL) return false;

  int len = (int)strlen(msg);
  if (len <= 0) return false;

  WIFI_UART.print("AT+CIPSEND=");
  WIFI_UART.print(len);
  WIFI_UART.print("\r\n");
  delay(50);

  WIFI_UART.write((const uint8_t*)msg, len);
  delay(50);

  return true;
}

static String readFromServer() {
  char buf[256];
  int  len = 0;

  memset(buf, 0, sizeof(buf));

  if (WIFI_UART.available()) {
    delay(10);
    while (WIFI_UART.available()) {
      char c = (char)WIFI_UART.read();
      if (len < (int)sizeof(buf) - 1) {
        buf[len++] = c;
        buf[len] = '\0';
      } else {
        memset(buf, 0, sizeof(buf));
        len = 0;
      }
    }
  }

  if (len <= 0) return "";

  char* ipd = strstr(buf, "+IPD");
  if (!ipd) return "";

  char* colon = strchr(ipd, ':');
  if (!colon || *(colon + 1) == '\0') return "";

  return String(colon + 1);
}

/* ===================== Radar helpers ===================== */
static void sendRadarCmd(const byte* cmd, int len) {
  for (int i = 0; i < len; i++) RADAR_UART.write(cmd[i]);
}

static void processRadarByte(byte data) {
  static bool inPacket = false;
  static byte buf[MAX_PACKET_LEN];
  static int idx = 0;
  static byte last = 0;

  static bool fallDetected = false;  // 標記是否已經發送過跌倒事件

  if (!inPacket) {
    if (last == HEADER1 && data == HEADER2) {
      inPacket = true;
      idx = 0;
      buf[idx++] = HEADER1;
      buf[idx++] = HEADER2;
    }
  } else {
    if (idx < MAX_PACKET_LEN) {
      buf[idx++] = data;
    } else {
      inPacket = false;
      idx = 0;
    }

    if (idx >= 2 && buf[idx - 2] == TAIL1 && buf[idx - 1] == TAIL2) {

      // 偵測跌倒事件，並且只發送一次
      if (isFallPacket(buf, idx) && !fallDetected) {
        sendToServer("1\r\n");  // 發送 "1" 到伺服器
        fallDetected = true;  // 設置已發送過，避免重複發送
      }

      // 偵測身體移動事件
      if (isBodyMovementPacket(buf, idx)) {
        int movementValue = buf[6];
        unsigned long now = millis();
        if ((now - lastMoveMs > 300) && (movementValue != lastMoveVal)) {
          char msg[32];
          snprintf(msg, sizeof(msg), "[7,%d]\r\n", movementValue);
          sendToServer(msg);
          lastMoveMs = now;
          lastMoveVal = movementValue;
        }
      }

      inPacket = false;
      idx = 0;
    }
  }

  last = data;
}

static bool isFallPacket(const byte* buf, int len) {
  if (len < 10) return false;
  return (buf[2] == 0x83 && buf[3] == 0x01 && buf[6] == 0x01);
}

static bool isBodyMovementPacket(const byte* buf, int len) {
  if (len != 10) return false;
  if (buf[0] != 0x53 || buf[1] != 0x59) return false;
  if (buf[2] != 0x80 || buf[3] != 0x03) return false;
  if (buf[4] != 0x00 || buf[5] != 0x01) return false;
  if (buf[8] != 0x54 || buf[9] != 0x43) return false;
  return true;
}
