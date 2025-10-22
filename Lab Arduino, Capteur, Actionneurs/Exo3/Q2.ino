/*
  Module: serial_motor_control.ino
  --------------------------------
  This Arduino sketch controls a DC motor using the Adafruit Motor Shield
  library (AFMotor). The motor speed can be adjusted via Serial input.

  Features:
    - Enter a value between 0 and 255 through the Serial Monitor.
    - 0 stops the motor.
    - Values 1–255 set the motor speed in the forward direction.
    - Feedback messages are printed to Serial for status updates.

  Baud rate: 9600
*/

#include <AFMotor.h>

AF_DCMotor motor(1);  // Initialize motor on port 1
int speedValue = 0;   // Current motor speed (0–255)

void setup() {
  /*
    Initialize Serial communication and motor settings.

    - Motor initially stopped and released.
    - Serial monitor initialized for user input.
  */
  Serial.begin(9600);
  motor.setSpeed(0);
  motor.run(RELEASE);
}

void loop() {
  /*
    Continuously check for Serial input to control motor speed.

    - Reads input until newline character.
    - Trims whitespace and converts to integer.
    - Constrains value between 0 and 255.
    - Updates motor speed and state accordingly.
  */

  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();  // Remove any leading/trailing whitespace

    if (input.length() > 0) {
      int newSpeed = input.toInt();            // Convert input to integer
      newSpeed = constrain(newSpeed, 0, 255); // Ensure within valid range

      if (newSpeed == 0) {
        motor.run(RELEASE);                   // Stop the motor
        Serial.println("Motor arrêté.");
      } else {
        motor.setSpeed(newSpeed);             // Set new speed
        motor.run(FORWARD);                   // Run motor forward
        Serial.print("Motor tourne à la vitesse: ");
        Serial.println(newSpeed);
      }

      speedValue = newSpeed;  // Update current speed
    }
  }
}
