/*
  Module: armed_motion_buzzer.ino
  --------------------------------
  This Arduino sketch implements a motion detection system with a PIR sensor,
  an LED, and a controllable buzzer. The buzzer can be armed or disarmed via
  the Serial Monitor.

  Features:
    - Motion detected: LED turns ON, message printed to Serial.
    - Buzzer can be armed ('A') or disarmed ('D') via Serial input.
    - When armed and motion is detected, the buzzer sounds for a fixed duration.
    - When no motion, the LED turns OFF and the buzzer stops after the duration.

  Baud rate: 9600
*/

int pir = 2;                 // Pin connected to the PIR sensor
int buzzer = 8;              // Pin connected to the buzzer
int led = 10;                // Pin connected to the LED
int etat = LOW;              // Motion detection state
int val = 0;                 // Current PIR sensor reading

unsigned long buzzTemps = 0; // Timestamp when buzzer was activated
unsigned long buzzDuration = 3000; // Duration for buzzer to stay ON (ms)
bool etatBuzzer = false;     // Current buzzer state
char buzzerMode = 'D';       // 'A' = armed, 'D' = disarmed

void setup() {
  /*
    Initialize Serial communication and configure I/O pins.

    - PIR sensor as INPUT
    - LED and buzzer as OUTPUT, initially OFF
    - Serial prompt for arming/disarming the buzzer
  */
  pinMode(pir, INPUT);
  pinMode(led, OUTPUT);
  pinMode(buzzer, OUTPUT);
  digitalWrite(buzzer, LOW);
  digitalWrite(led, LOW);

  Serial.begin(9600);
  Serial.println("Entrer 'A' pour armer le buzzer ou 'D' pour le désarmer");
  delay(1000);
}

void loop() {
  /*
    Main loop:
      - Checks Serial input to arm/disarm buzzer
      - Reads PIR sensor for motion
      - Controls LED and buzzer based on motion and buzzer mode
  */

  // Check for Serial input to arm/disarm buzzer
  if (Serial.available() > 0) {
    char input = Serial.read();
    if (input == 'A' || input == 'a') {
      buzzerMode = 'A';
      Serial.println("Buzzer armé");
    } else if (input == 'D' || input == 'd') {
      buzzerMode = 'D';
      digitalWrite(buzzer, LOW);
      etatBuzzer = false;
      Serial.println("Buzzer désarmé");
    }
  }

  // Read PIR sensor state
  val = digitalRead(pir);

  if (val == HIGH) {
    // Motion detected
    digitalWrite(led, HIGH);
    if (etat == LOW) {
      Serial.println("Mouvement détecté");
      etat = HIGH;
    }

    // Activate buzzer if armed and not already on
    if (buzzerMode == 'A' && !etatBuzzer) {
      etatBuzzer = true;
      buzzTemps = millis();
      digitalWrite(buzzer, HIGH);
    }
  } else {
    // No motion detected
    digitalWrite(led, LOW);
    if (etat == HIGH) {
      Serial.println("Mouvement terminé");
      etat = LOW;
    }

    // Turn off buzzer after its duration has passed
    if (etatBuzzer && millis() - buzzTemps >= buzzDuration) {
      digitalWrite(buzzer, LOW);
      etatBuzzer = false;
    }
  }
}
