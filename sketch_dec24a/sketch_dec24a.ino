#include <Arduino.h>
#include <string.h>

#define WIFI_SSID        "YOUR_WIFI_SSID"
#define WIFI_PASSWORD    "YOUR_WIFI_PASSWORD"
#define SERVER_IP        "10.77.252.61"
#define SERVER_PORT_STR  "8000"

void setup() {
  Serial1.begin(115200);  // UART1 連接 Wi-Fi 模組
  Serial.begin(115200);   // 初始化串口監控輸出
  delay(1000); // 程式初始化時稍微等待
}

void loop() {
  // 連接 Wi-Fi 模組
  sendATCommand("AT\r\n", 2000);    // 發送 AT 指令
  sendATCommand("AT+RST\r\n", 2000); // 重啟 Wi-Fi 模組
  sendATCommand("AT+GMR\r\n", 2000); // 取得模組版本
  sendATCommand("AT+CIFSR\r\n", 2000); // 取得 IP 地址
  sendATCommand("AT+CWMODE=1\r\n", 2000); // 設置 Wi-Fi 為 Station 模式
  
  // 連接 Wi-Fi
  String connectCommand = "AT+CWJAP=\"" WIFI_SSID "\",\"" WIFI_PASSWORD "\"\r\n";
  sendATCommand(connectCommand.c_str(), 5000); // 連接 Wi-Fi
  
  // 建立 TCP 連線
  String tcpCommand = "AT+CIPSTART=\"TCP\",\"" SERVER_IP "\"," SERVER_PORT_STR "\r\n";
  sendATCommand(tcpCommand.c_str(), 5000); // 建立 TCP 連線
  
  // 發送數據
  if (Serial1.available() != 0) {
    sendATCommand("AT+CIPSEND=6\r\n", 2000); // 告訴模組準備發送數據
    delay(1000); // 等待一下，確保 AT+CIPSEND 指令成功
    Serial1.print("over\r\n"); // 發送資料
  }

  delay(10000); // 延遲 10 秒後再執行下一次循環
}

// 傳送 AT 指令並等待回應
void sendATCommand(const char* command, int delayTime) {
  Serial1.print(command);  // 發送 AT 指令
  delay(delayTime);        // 等待回應
  while (Serial1.available()) {
    String response = Serial1.readString(); // 讀取回應
    Serial.println(response);               // 輸出到串口監控
  }
}
