#include <Arduino.h>
#include "BluetoothSerial.h"

// Check if Bluetooth is properly enabled in the board config (sanity check)
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

BluetoothSerial SerialBT;
const int ONBOARD_LED = 2;

void setup() {
  Serial.begin(115200);
  pinMode(ONBOARD_LED, OUTPUT);
  
  // Start Bluetooth with the device name you will see on your phone
  SerialBT.begin("ServoBot_BT"); 
  
  delay(1000);
  Serial.println("\n--- Bluetooth Receiver Test ---");
  Serial.println("1. Turn on Bluetooth on your phone.");
  Serial.println("2. Pair with the device named 'ServoBot_BT'.");
  Serial.println("3. Open a Bluetooth Terminal app and send a message/character!");
}

void loop() {
  // Check if data is coming in from the phone via Bluetooth
  if (SerialBT.available()) {
    char incomingChar = SerialBT.read();
    
    // Print what we received to the VS Code Serial Monitor
    Serial.print("Received from phone: ");
    Serial.println(incomingChar);
    
    // Quick flash of the onboard LED for visual confirmation
    digitalWrite(ONBOARD_LED, HIGH);
    delay(100); 
    digitalWrite(ONBOARD_LED, LOW);
  }
  
  delay(20); // Small delay for stability
}