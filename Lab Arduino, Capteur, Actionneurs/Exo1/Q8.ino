/*
  Module: dual_led_blink_control.ino
  ----------------------------------
  This Arduino sketch allows the user to control the blinking rate of
  two LEDs independently through serial input.

  The user provides two period values (in milliseconds) via the Serial Monitor:
    - The first value (P1) controls the blinking rate of LED1.
    - The second value (P2) controls the blinking rate of LED2.

  The LEDs then toggle ON/OFF at their respective intervals without
  blocking the main program using the `millis()` function.

  Baud rate: 9600
*/

int led1 = 9;                // Pin for LED 1
int led2 = 2;                // Pin for LED 2
unsigned long P1 = 0;        // Period for LED 1 blinking (in ms)
unsigned long P2 = 0;        // Period for LED 2 blinking (in ms)
unsigned long millis1 = 0;   // Timestamp for LED 1
unsigned long millis2 = 0;   // Timestamp for LED 2

void setup() {
  /*
    Initialize Serial communication and configure LED pins.

    - Sets both LED pins as outputs.
    - Turns both LEDs off initially.
    - Prompts the user to enter two period values via Serial.
  */
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);

  Serial.begin(9600);
  Serial.println("Donner 2 périodes en millisecondes (P1 et P2):");
}

void loop() {
  /*
    Continuously checks for serial input and updates LED blinking rates.

    - Reads two integer values (P1 and P2) from the Serial Monitor.
    - Each LED blinks at the corresponding period without delay(),
      using non-blocking timing with `millis()`.
  */

  // Read new period values from Serial input if available
  if (Serial.available() > 0) {
    P1 = Serial.parseInt();  // Parse first period (LED1)
    P2 = Serial.parseInt();  // Parse second period (LED2)

    // Display current LED periods if both are valid
    if (P1 > 0 && P2 > 0) {
      Serial.print("LED1: ");
      Serial.print(P1);
      Serial.print(" ms, LED2: ");
      Serial.print(P2);
      Serial.println(" ms");
    }

    // Clear the Serial buffer to prepare for next input
    while (Serial.available()) {
      Serial.read();
    }
  }

  // Toggle LED1 based on its period (non-blocking)
  if (millis() - millis1 >= P1 && P1 > 0) {
    millis1 = millis();  // Update timestamp
    digitalWrite(led1, !digitalRead(led1));  // Toggle LED1 state
  }

  // Toggle LED2 based on its period (non-blocking)
  if (millis() - millis2 >= P2 && P2 > 0) {
    millis2 = millis();  // Update timestamp
    digitalWrite(led2, !digitalRead(led2));  // Toggle LED2 state
  }
}
