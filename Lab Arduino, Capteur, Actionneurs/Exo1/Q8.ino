int led1 = 9;
int led2 = 2;
unsigned long P1 = 0;
unsigned long P2 = 0;
unsigned long millis1 = 0;
unsigned long millis2 = 0;

void setup(){
    pinMode(led1,OUTPUT);
    pinMode(led2,OUTPUT);
    digitalWrite(led1,LOW);
    digitalWrite(led2,LOW);

    Serial.begin(9600);
    Serial.println("donner 2 periodes en ms");

}

void loop(){
    if(Serial.available()>0){
        P1 = Serial.parseInt();
        P2 = Serial.parseInt();
        if(P1>0 && P2>0){
            Serial.print("LED1: ");
            Serial.print("P1");
            Serial.print("");
            Serial.print("ms,LED2: ");
            Serial.print("P2");
            Serial.print("ms");
        }
        while(Serial.available()) Serial.read();
    
    }

    if(millis() - millis1 >= P1){
        millis1 = millis();
        digitalWrite(led1, !digitalRead(led1));
    }
    if(millis() - millis2 >= P2){
        millis2 = millis();
        digitalWrite(led2, !digitalRead(led2));
    }
    
}
