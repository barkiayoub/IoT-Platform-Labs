/*
  Module: serial_servo_control.ino
  --------------------------------
  This Arduino sketch controls a servo motor using Serial input.

  Features:
    - Enter a value between 0 and 180 via the Serial Monitor.
    - The servo moves to the specified angle.
    - Feedback is printed to Serial indicating the servo's current angle.

  Baud rate: 9600
*/

#include <Servo.h>

Servo myServo;  // Create servo object
int angle = 0;  // Current servo angle

void setup() {
  /*
    Initialize Serial communication and attach the servo to pin 9.
  */
  Serial.begin(9600);
  myServo.attach(9);
}

void loop() {
  /*
    Continuously check for Serial input to control servo position.

    - Reads input until newline.
    - Trims whitespace.
    - Converts input to integer and constrains between 0 and 180.
    - Moves the servo to the specified angle.
    - Prints feedback to Serial Monitor.
  */
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();  // Remove leading/trailing whitespace

    if (input.length() > 0) {
      int newAngle = input.toInt();        // Convert input to integer
      newAngle = constrain(newAngle, 0, 180); // Constrain to valid servo range

      myServo.write(newAngle);             // Move servo to new angle
      Serial.print("Servo tourne à l'angle: ");
      Serial.print(newAngle);
      Serial.println("°");

      angle = newAngle;                     // Update current angle
    }
  }
}
