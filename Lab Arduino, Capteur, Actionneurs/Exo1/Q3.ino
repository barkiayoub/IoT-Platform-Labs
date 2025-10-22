/*
  Module: serial_led_control.ino
  ------------------------------
  This Arduino sketch demonstrates bidirectional communication using
  the Serial interface.

  The program listens for incoming characters ('a' or 'e') from the
  Serial Monitor and controls an LED connected to pin 9 accordingly:
    - Sending 'a' turns the LED on.
    - Sending 'e' turns the LED off.
  It also provides feedback messages through the Serial Monitor.

  Baud rate: 9600
*/

int led = 9;         // LED pin number
char octet_rx = 0;   // Variable to store received serial data

void setup() {
  /*
    Initialize Serial communication and configure LED pin.

    This function runs once when the Arduino board starts.
    It sets the baud rate for Serial communication and prepares
    the LED pin as an output.
  */
  Serial.begin(9600);
  pinMode(led, OUTPUT);
}

void loop() {
  /*
    Continuously check for serial input and control the LED accordingly.

    - Reads incoming serial data.
    - If 'a' is received, turns on the LED and prints "LED allumée".
    - If 'e' is received, turns off the LED and prints "LED éteinte".
  */
  if (Serial.available() > 0) {
    octet_rx = Serial.read();  // Read one byte from Serial buffer
    delay(500);                // Short delay for stability

    if (octet_rx == 'a') {
      digitalWrite(led, HIGH);        // Turn LED on
      Serial.println("LED allumée");  // Feedback message
    }

    if (octet_rx == 'e') {
      digitalWrite(led, LOW);         // Turn LED off
      Serial.println("LED éteinte");  // Feedback message
    }
  }
}
