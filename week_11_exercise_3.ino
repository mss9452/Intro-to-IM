const int potPin = A1;
const int ledPin = 9;

unsigned long previousTime = 0;
unsigned long ledTime = 0;

bool ledOn = false;

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Receive a message from p5.js
  if (Serial.available() > 0) {
    int bounce = Serial.parseInt();

    if (bounce == 1) {
      digitalWrite(ledPin, HIGH);
      ledTime = millis();
      ledOn = true;
    }
  }

  // Turn the LED off after 150 milliseconds
  if (ledOn && millis() - ledTime >= 150) {
    digitalWrite(ledPin, LOW);
    ledOn = false;
  }

  // Send potentiometer value to p5.js
  if (millis() - previousTime >= 30) {
    previousTime = millis();

    int potValue = analogRead(potPin);
    Serial.println(potValue);
  }
}
