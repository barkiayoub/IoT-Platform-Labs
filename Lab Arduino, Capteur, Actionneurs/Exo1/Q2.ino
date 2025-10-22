/*
  Module: serial_message_printer.ino
  ----------------------------------
  This Arduino sketch demonstrates how to send multiple greeting messages
  to the Serial Monitor at regular time intervals.

  The program initializes serial communication at 9600 baud and repeatedly
  prints greetings in Arabic, Amazigh, and French every second.
*/

void setup() {
  /*
    Initialize Serial communication.

    This function runs once when the Arduino board starts.
    It sets the data transmission rate (baud rate) to 9600 bits per second.
  */
  Serial.begin(9600);
}

void loop() {
  /*
    Continuously print greetings to the Serial Monitor.

    This function runs repeatedly after setup() finishes.
    It sends three greetings in different languages and waits one second
    before repeating the process.
  */

  Serial.println("Salam Alaykom");   // Arabic greeting
  Serial.println("Azul Fellawn");    // Amazigh greeting
  Serial.println("Bonjour à tous");  // French greeting
  delay(1000);                       // Wait 1 second before repeating
}
