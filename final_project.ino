const int joystickX = A0;
const int joystickY = A2;
const int potPin = A5;

const int endPin = 3;
const int motorPin = 10;

// Feedback timing
unsigned long feedbackStartTime = 0;
bool feedbackOn = false;

void setup() {
  Serial.begin(9600);

  pinMode(endPin, INPUT_PULLUP);
  pinMode(motorPin, OUTPUT);

  digitalWrite(motorPin, LOW);
}

void loop() {
  // Read joystick and potentiometer.
  int xValue = analogRead(joystickX);
  int yValue = analogRead(joystickY);
  int potValue = analogRead(potPin);

  // Read the End Attempt button.
  int endAttempt = digitalRead(endPin);

  // Send four readings to p5.js.
  Serial.print(xValue);
  Serial.print(",");
  Serial.print(yValue);
  Serial.print(",");
  Serial.print(potValue);
  Serial.print(",");
  Serial.println(endAttempt);

  // Receive feedback messages from p5.js.
  if (Serial.available() > 0) {
    char message = Serial.read();

    // Vibrate when an attempt ends or a level is completed.
    if (message == 'D') {
      digitalWrite(motorPin, HIGH);

      feedbackStartTime = millis();
      feedbackOn = true;
    }
  }

  // Turn off the vibration motor after 500 ms.
  if (feedbackOn && millis() - feedbackStartTime >= 500) {
    digitalWrite(motorPin, LOW);
    feedbackOn = false;
  }

  delay(50);
}