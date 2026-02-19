// Pin Definitions
const int buttonPin = 2;
const int irPin = 3;

const int ledPin = 8;
const int buzzerPin = 9;
const int relayPin = 10;

void setup() {
  // Configure input pins
  pinMode(buttonPin, INPUT_PULLUP);   // Using internal pull-up
  pinMode(irPin, INPUT);              // Digital sensor

  // Configure output pins
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(relayPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  // Read Inputs
  int buttonState = digitalRead(buttonPin);
  int irState = digitalRead(irPin);

  // Button is active LOW because of INPUT_PULLUP
  bool buttonPressed = (buttonState == LOW);
  bool objectDetected = (irState == LOW);  // IR modules usually active LOW

  // Control Logic
  if (buttonPressed && objectDetected) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(relayPin, HIGH);

    Serial.println("Full System Activated");

  } 
  else if (buttonPressed) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(relayPin, LOW);

    Serial.println("Manual LED Control");

  } 
  else if (objectDetected) {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(relayPin, LOW);

    Serial.println("Object Detected");

  } 
  else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(relayPin, LOW);

    Serial.println("System Idle");
  }

  delay(100);  // Small delay for stability
}
