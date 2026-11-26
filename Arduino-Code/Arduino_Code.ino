#include <Wire.h>
#include <Adafruit_MLX90614.h>

Adafruit_MLX90614 mlx = Adafruit_MLX90614();

// L298N motor pins
const int IN1 = 7;
const int IN2 = 8;
const int IN3 = 9;
const int IN4 = 10;

// Relay pin
const int RELAY_PIN = 6;

// Adjust after testing
const float FIRE_TEMP = 50.0;

// Change to LOW if your relay is active LOW
const int RELAY_ON = HIGH;
const int RELAY_OFF = LOW;

bool fireDetected = false;

void stopRobot() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  stopRobot();
  digitalWrite(RELAY_PIN, RELAY_OFF);

  if (!mlx.begin()) {
    Serial.println("MLX90614 sensor not found!");
    while (true) {
      stopRobot();
      digitalWrite(RELAY_PIN, RELAY_OFF);
      delay(1000);
    }
  }

  Serial.println("Smart Fire Fighting Robot Started");
}

void loop() {
  float temperature = mlx.readObjectTempC();

  Serial.print("Object Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  if (temperature >= FIRE_TEMP) {
    fireDetected = true;
  }

  if (fireDetected) {
    stopRobot();

    Serial.println("Fire detected! Water pump ON");
    digitalWrite(RELAY_PIN, RELAY_ON);

    delay(5000);

    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("Water pump OFF");

    // Keep robot stopped after detection
    stopRobot();

    while (true) {
      delay(1000);
    }
  } else {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    moveForward();
  }

  delay(500);
}
