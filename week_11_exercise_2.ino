int ledPin = 9;

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Check whether p5.js sent a value
  if (Serial.available() > 0) {

    // Read the brightness value from p5.js
    int brightness = Serial.parseInt();

    // Control LED brightness
    analogWrite(ledPin, brightness);
  }
}
