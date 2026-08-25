

#define SENSORPIN3 A5

#define LEDPIN1 12
#define LEDPIN2 13
#define SENSORPIN 4
#define SENSORPIN2 5


int how_manny_boxes_are_there = 2;

void setup() {
pinMode(LEDPIN1, OUTPUT);
pinMode(LEDPIN2, OUTPUT);
pinMode(SENSORPIN, INPUT);
pinMode(SENSORPIN2, INPUT);  

int buton1 = analogRead(SENSORPIN3);



pinMode(SENSORPIN3, INPUT_PULLUP);

Serial.begin(9600);

digitalWrite(LEDPIN1, HIGH);
digitalWrite(LEDPIN2, LOW);



}
int punt2b = how_manny_boxes_are_there;
int punt = 0;
void loop() {
  int buton1 = analogRead(SENSORPIN3);

  Serial.print(buton1);

  if ((buton1 < 900) && 
      (digitalRead(SENSORPIN) == HIGH || digitalRead(SENSORPIN2) == HIGH)) {
      
      while (buton1 > 900) {
        digitalRead(SENSORPIN3);
        buton1 = SENSORPIN3;
        digitalWrite(LEDPIN1, LOW);

      }

      digitalWrite(LEDPIN1, HIGH);
  }



}
