#define LED_PIN D4  // 設定 D4 腳位為 LED 控制腳位

void setup() {
  pinMode(LED_PIN, OUTPUT);  // 設定 D4 腳位為輸出
}

void loop() {
  for (int i = 0; i < 3; i++) {  // 讓 LED 閃爍 3 次
    digitalWrite(LED_PIN, HIGH);  // 打開 LED
    delay(500);                   // 等待 500 毫秒
    digitalWrite(LED_PIN, LOW);   // 關閉 LED
    delay(500);                   // 等待 500 毫秒
  }
  delay(1000);  // 閃爍結束後等待 1 秒再重複
}
