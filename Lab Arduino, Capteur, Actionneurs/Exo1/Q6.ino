/*
  Module: serial_led_control_extended.ino
  ---------------------------------------
  This Arduino sketch demonstrates serial communication for controlling
  an LED connected to pin 9. It listens for commands sent from the
  Serial Monitor and performs actions accordingly:

    - 'a': Turn the LED on.
    - 'e': Turn the LED off.
    - 'c': Make the LED blink continuously until another command is received.
    - 'i': Invert the LED state (toggle ON/OFF).

  Baud rate: 9600
*/

int led = 9;          // Pin number for the LED
char octet_rx = 0;    // Variable to store received character

void setup() {
  /*
    Initialize Serial communication and configure the LED pin.

    This function runs once when the Arduino starts.
  */
  Serial.begin(9600);
  pinMode(led, OUTPUT);
}

void loop() {
  /*
    Continuously listen for serial commands and execute corresponding actions.

    Commands:
      'a' → Turn LED ON.
      'e' → Turn LED OFF.
      'c' → Blink LED continuously until another command interrupts.
      'i' → Invert current LED state.
  */
  if (Serial.available() > 0) {
    octet_rx = Serial.read();  // Read incoming byte
    delay(200);                // Small delay to ensure stability

    if (octet_rx == 'a') {
      digitalWrite(led, HIGH);         // Turn LED on
      Serial.println("LED allumée");
    }

    else if (octet_rx == 'e') {
      digitalWrite(led, LOW);          // Turn LED off
      Serial.println("LED éteinte");
    }

    else if (octet_rx == 'c') {
      Serial.println("LED clignote");  // Notify blinking start

      // Blink LED continuously until a new command is received
      while (true) {
        if (Serial.available() > 0) {
          char nextChar = Serial.read();
          if (nextChar != 'c' && nextChar != '\n' && nextChar != '\r') {
            break;  // Exit blinking loop if a different command is received
          }
        }

        digitalWrite(led, HIGH);
        delay(500);
        digitalWrite(led, LOW);
        delay(500);
      }
    }

    else if (octet_rx == 'i') {
      Serial.println("LED inversée");
      digitalWrite(led, !digitalRead(led));  // Toggle LED state
    }
  }
}
