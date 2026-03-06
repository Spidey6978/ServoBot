#include <Arduino.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// --- PIN DEFINITIONS ---
const int ONBOARD_LED = 2;

// Left Motor (Motor A)
const int ENA = 14; 
const int IN1 = 27; 
const int IN2 = 26; 

// Right Motor (Motor B)
const int IN3 = 25; 
const int IN4 = 33; 
const int ENB = 32; 

// Motor Speed (0 to 255)
const int SPEED = 200; 
const int TURN_SPEED = 180;

// Function Declarations
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopMotors();

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ServoBot_BT"); 
  
  // Set all motor control pins to outputs
  pinMode(ONBOARD_LED, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Ensure motors are stopped on boot
  stopMotors();

  delay(1000);
  Serial.println("\n--- ServoBot Motor Test Ready ---");
}

void loop() {
  if (SerialBT.available()) {
    char incomingChar = SerialBT.read();
    Serial.print("Command: ");
    Serial.println(incomingChar);
    
    // Flash LED on command receipt
    digitalWrite(ONBOARD_LED, HIGH);

    // Map Bluetooth characters to motor actions
    switch (incomingChar) {
      case 'F': moveForward(); break;
      case 'B': moveBackward(); break;
      case 'L': turnLeft(); break;
      case 'R': turnRight(); break;
      case 'S': stopMotors(); break;
      default: stopMotors(); break; // Stop if unknown command
    }
    
    delay(50); 
    digitalWrite(ONBOARD_LED, LOW);
  }
}

// --- MOTOR MOVEMENT FUNCTIONS ---

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, SPEED); 
  analogWrite(ENB, SPEED);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, SPEED);
  analogWrite(ENB, SPEED);
}

void turnLeft() {
  // Left motor goes backward, Right motor goes forward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void turnRight() {
  // Left motor goes forward, Right motor goes backward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}