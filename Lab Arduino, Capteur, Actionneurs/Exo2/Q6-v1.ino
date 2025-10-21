int pit = 2;
int buzzer = 8;
int led = 10;
int etat =LOW;
int val = 0;

void setup(){
    pinMode(pir,INPUT);
    pinMode(led,OUTPUT);
    pinMode(buzzer,OUTPUT);
    digitalWrite(buzzer,LOW);
    ditialWrite(led,LOW);
    Serial.begin(9600);
}

void loop(){
    if(val == HIGH){
        digitalWrite(buzzer,HIGH);
        digitalWrite(led,HIGH);
        if(etat ==LOW){
            Serial.println("Movement detecte");
            etat = HIGH;
        }
    }
    else {
        digitalWrite(buzzer,LOW);
        digitalWrite(led,LOW);
        if(etat == HIGH){
            Serial.println("Motion termine");
            etat = LOW;
        }
    }
}
