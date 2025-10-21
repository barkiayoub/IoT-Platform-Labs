/*Envoi et reception d'un message du port serie*/

int leg =9;
char octet_rx = 0;
void setup(){
	Serial.begin(9600);
}
void loop(){
	if(Serial.available()>0){
	octet_rx=Serial.read();
	delay(2000);
	if(octet_rx =='a'){digitalWrite(led,HIGH);
	Serial.println("LED allumee");}
	
	if(octet_rx =='e'){
	digitalWrite(led,LOW);
	Serial.println("LED etient");
	}
	
	if(octet_rx =='c'){
	Serial.println("LED clignote");
	While(true){
	if(Serial.read() == '\n' || Serial.read() == '\r'){
	continue;}
	difitalWrite(led,LOW);
	delay(500);
	digitalWrite(led,HIGH);
	delay(500);
	if(Serial.available () > 0) {
	if(Serial.read() != 'c'){break;}
	}
	}
	if(octet_rx =='i'){
	Serial.println("LED inversee");
	digitalWrite(led,!digitalRead(led));}
}
