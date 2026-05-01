void setup() {
  Serial.begin(115200);        // Debug
}

void loop() {
  Serial.write("123");
  delay(1000);
  if (Serial.available()>0) {
    char receivedChar = Serial.read();
    Serial.write(receivedChar);
    Serial.write("999");
  }
}