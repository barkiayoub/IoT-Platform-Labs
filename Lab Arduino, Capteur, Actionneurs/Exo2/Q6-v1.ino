/*
  Module: motion_detection_system.ino
  -----------------------------------
  This Arduino sketch implements a simple motion detection system using a PIR sensor,
  a buzzer, and an LED.

  - When motion is detected by the PIR sensor:
      → The LED and buzzer are activated.
      → A message "Mouvement détecté" is printed to the Serial Monitor.
  - When no motion is detected:
      → The LED and buzzer are turned off.
      → A message "Mouvement terminé" is printed.

  Baud rate: 9600
*/

int pir = 2;           // Pin connected to the PIR sensor
int buzzer = 8;        // Pin connected to the buzzer
int led = 10;          // Pin connected to the LED
int etat = LOW;        // Current motion detection state
int val = 0;           // Variable to store PIR sensor reading

void setup() {
  /*
    Initialize Serial communication and configure I/O pins.

    - PIR sensor is set as INPUT.
    - LED and buzzer are set as OUTPUT.
    - Both LED and buzzer start in the OFF state.
  */
  pinMode(pir, INPUT);
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);

  digitalWrite(buzzer, LOW);
  digitalWrite(led, LOW);

  Serial.begin(9600);
  Serial.println("Système de détection de mouvement initialisé");
}

void loop() {
  /*
    Continuously monitor the PIR sensor and update output devices accordingly.

    - If motion is detected (val == HIGH):
        → Activates LED and buzzer.
        → Prints "Mouvement détecté" once when state changes.
    - If no motion (val == LOW):
        → Deactivates LED and buzzer.
        → Prints "Mouvement terminé" once when state changes.
  */

  val = digitalRead(pir);  // Read PIR sensor state

  if (val == HIGH) {
    digitalWrite(buzzer, HIGH);
    digitalWrite(led, HIGH);

    if (etat == LOW) {  // Detect transition from no motion to motion
      Serial.println("Mouvement détecté");
      etat = HIGH;
    }
  } else {
    digitalWrite(buzzer, LOW);
    digitalWrite(led, LOW);

    if (etat == HIGH) {  // Detect transition from motion to no motion
      Serial.println("Mouvement terminé");
      etat = LOW;
    }
  }
}
