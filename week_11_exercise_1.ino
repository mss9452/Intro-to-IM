void setup() {
  Serial.begin(9600);
}

void loop() {
  int potentiometer = analogRead(A1);

  int mappedPotValue = map(potentiometer, 0, 1023, 0, 255);

  Serial.println(mappedPotValue);

  delay(100);
}
