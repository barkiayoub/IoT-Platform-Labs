/*
  Module: serial_stepper_control.ino
  ----------------------------------
  This Arduino sketch controls a stepper motor using Serial input via the
  Adafruit Motor Shield library (AFMotor).

  Features:
    - 'A': Rotate the stepper motor forward 500 steps.
    - 'R': Rotate the stepper motor backward 500 steps.
    - 'S': Stop the motor (release coils).
    - Feedback messages are printed to Serial indicating motor action.

  Baud rate: 9600
*/

#include <AFMotor.h>

char input;                        // Variable to store serial input
AF_Stepper moteurPas(200, 2);      // Initialize stepper: 200 steps/rev on port 2

void setup() {
  /*
    Initialize Serial communication and set stepper motor speed.

    - Stepper motor speed set to 100 RPM.
    - Serial instructions printed for user guidance.
  */
  Serial.begin(9600);
  moteurPas.setSpeed(100);  // Set stepper speed (RPM)
  Serial.println("Entrez 'A' pour tourner en avant, 'R' pour tourner en arrière, 'S' pour arrêter");
}

void loop() {
  /*
    Continuously check Serial input and control stepper motor accordingly.

    - 'A': Step forward 500 steps using SINGLE step mode.
    - 'R': Step backward 500 steps using SINGLE step mode.
    - 'S': Release the motor (stop movement).
  */
  if (Serial.available() > 0) {
    input = Serial.read();

    if (input == 'A') {
      moteurPas.step(500, FORWARD, SINGLE);
      Serial.println("Tourne avant");
    } 
    else if (input == 'R') {
      moteurPas.step(500, BACKWARD, SINGLE);
      Serial.println("Tourne arrière");
    } 
    else if (input == 'S') {
      moteurPas.release();  // Stop motor
      Serial.println("Moteur arrêté");
    }
  }
}
