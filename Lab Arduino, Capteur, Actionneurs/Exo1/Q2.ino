/* IMPRESSION DE CARACTERES PAR L'ARDUINO */

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.println("Salam Alaykom");
  Serial.println("Azul Fellawn");
  Serial.println("Bonjour à tous");
  delay(1000);
}
