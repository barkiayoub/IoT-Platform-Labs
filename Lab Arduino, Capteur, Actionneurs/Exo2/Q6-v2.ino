int pit = 2;
int buzzer = 8;
int led = 10;
int etat =LOW;
int val = 0;

unsigned long buzztemps = 0;
unsigned long buzzDuration = 3000;
bool etatbuzzer = false;
char buzzerMode='D';

void setup(){
    pinMode(pir,INPUT);
    pinMode(led,OUTPUT);
    pinMode(buzzer,OUTPUT);
    digitalWrite(buzzer,LOW);
    ditialWrite(led,LOW);
    Serial.begin(9600);
    Serial.println("entrer A pour armer le buzzer ou D pour le desarmer");
    delay(1000);
}

void loop(){
    if(Serial.available()>0){
        char input = Serial.read();
        if(input == 'A' || input == 'a'){
            buzzerMode='A';
            Serial.println("Buzzer armee");
    } 
    else if (input == 'D' || input == 'd') {
        buzzerMode = 'D';
        digitalWrite(buzzer, LOW);
        etatbuzzer = false;
        Serial.println("Buzzer disarmee");
        }
    }

    val = digitalRead(pir);

if (val == HIGH) {
    digitalWrite(led, HIGH);
    if (etat == LOW) {
    Serial.println("Movement detecte");
    etat = HIGH;
    }

    if (buzzerMode == 'A' && !etatbuzzer) {
    etatbuzzer = true;
    buzztemps = millis();
    digitalWrite(buzzer, HIGH);
    }
}

} else {
    digitalWrite(led, LOW);
    if(etat == HIGH){
        Serial.println("Motion termine");
        etat=LOW;
    }
    if(etatbuzzer && millis()-buzztemps >=buzzDuration){
        digitalWrite(buzzer,LOW);
        etatbuzzer=false;
    }
}
