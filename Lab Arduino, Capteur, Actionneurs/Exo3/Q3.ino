#include <Servo.h>

Servo myServo;   
int angle = 0;   

void setup() {
  Serial.begin(9600);
  myServo.attach(9);  
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');  
    input.trim();  

    if (input.length() > 0) {
      int angle2 = input.toInt();             
      angle2 = constrain(angle2, 0, 180);    

      myServo.write(angle2);                   
      Serial.print("servo tourne a l'angle ");
      Serial.print(angle2);
      Serial.println("°");

      angle = angle2;
    }
  }
}
