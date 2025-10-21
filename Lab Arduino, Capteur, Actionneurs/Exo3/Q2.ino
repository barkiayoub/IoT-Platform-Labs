#include <AFMotor.h>
AF_DCMotor motor(1);

int speedValue = 0;  

void setup() {
  Serial.begin(9600);
  motor.setSpeed(0);
  motor.run(RELEASE);  
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() > 0) {
      int newSpeed = input.toInt();        
      newSpeed = constrain(newSpeed, 0, 255); 

      if (newSpeed == 0) {
        motor.run(RELEASE);  
        Serial.println("Motor arrete.");
      } else {
        motor.setSpeed(newSpeed);
        motor.run(FORWARD);  
        Serial.print("Motor tourne ");
        Serial.println(newSpeed);
      }

      speedValue = newSpeed;
    }
  }
}
