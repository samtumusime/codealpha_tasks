#define led1 3
#define led2 4
#define trig 9
#define echo 8

float distance;
float duration;


void setup() {
pinMode(led1, OUTPUT);
pinMode(led2, OUTPUT);
pinMode(trig, OUTPUT);
pinMode(echo, INPUT);
Serial.begin(9600);
}

void loop() {
digitalWrite(trig, LOW);
delayMicroseconds(2);
digitalWrite(trig, HIGH);
delayMicroseconds(10);
digitalWrite(trig, LOW);

duration = pulseIn(echo, HIGH);

distance = (duration * 0.034)/2;

Serial.print("distance: ");

Serial.print(distance);
Serial.println("cm");

if (distance<15){
  digitalWrite(led1,HIGH);
  digitalWrite(led2,LOW);
  Serial.print("elsa");

}

else {
   digitalWrite(led1,LOW);
  digitalWrite(led2,HIGH);
  Serial.print("arnold");

}


delay(200);


}
