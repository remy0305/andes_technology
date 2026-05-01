int stateCount = -1;       // 記錄變數，初始為 -1
int lastState  = HIGH;     // INPUT_PULLUP，未按下時是 HIGH

void setup() {
  Serial.begin(115200);

  pinMode(7, INPUT_PULLUP); // D7 按鈕
  pinMode(6, OUTPUT);
  pinMode(5, OUTPUT);

  digitalWrite(6, LOW);
  digitalWrite(5, LOW);
}

void loop() {
  int currentState = digitalRead(7);

  // ✅ 偵測「按下瞬間」：HIGH → LOW
  if (lastState == HIGH && currentState == LOW) {
    delay(30); // debounce

    stateCount++;
    if (stateCount > 2) {
      stateCount = 0;
    }

    Serial.print("stateCount = ");
    Serial.println(stateCount);
  }

  lastState = currentState;

  // 根據記錄值控制 D6 / D5
  if (stateCount == 0) {
    digitalWrite(6, HIGH);
    digitalWrite(5, LOW);
  }
  else if (stateCount == 1) {
    digitalWrite(6, LOW);
    digitalWrite(5, HIGH);
  }
  else if (stateCount == 2) {
    digitalWrite(6, HIGH);
    digitalWrite(5, HIGH);
  }
}
