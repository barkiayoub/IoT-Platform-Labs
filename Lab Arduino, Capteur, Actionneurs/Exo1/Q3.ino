/* Envoi et réception d'un message du port série */

int led = 9;
char octet_rx = 0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    octet_rx = Serial.read();
    delay(500);
    if (octet_rx == 'a') {
      digitalWrite(led, HIGH);
      Serial.println("LED allumée");
    }
    if (octet_rx == 'e') {
      digitalWrite(led, LOW);
      Serial.println("LED éteinte");
    }
  }
}
