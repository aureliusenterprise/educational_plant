
#define SENSORPIN1 A0
#define SENSORPIN2 A5

#define LEDPIN1 12
#define LEDPIN2 11
#define LEDPIN3 10

int how_manny_boxes_are_there = 2;

void setup() {
pinMode(LEDPIN1, OUTPUT);
pinMode(LEDPIN2, OUTPUT);
pinMode(LEDPIN3, OUTPUT);

int buton1 = analogRead(SENSORPIN1);
int buton2 = analogRead(SENSORPIN2);


pinMode(SENSORPIN1, INPUT_PULLUP);
pinMode(SENSORPIN2, INPUT_PULLUP);

Serial.begin(9600);

digitalWrite(LEDPIN1, LOW);
digitalWrite(LEDPIN2, HIGH);



}
int punt2b = how_manny_boxes_are_there;
int punt = 0;
void loop() {
  int buton1 = analogRead(SENSORPIN1);
  int buton2 = analogRead(SENSORPIN2);
  Serial.print(buton1);
  Serial.print(" - ");
  Serial.println(buton2);
  
  if ((buton1<900) && (buton2<900)){
    digitalWrite (LEDPIN1, LOW);
    

  }

  if (buton1>900){
    if ( punt == punt2b){
      digitalWrite(LEDPIN1, HIGH);
    }
    else {
      digitalWrite(LEDPIN2, LOW);
      digitalWrite(LEDPIN3, HIGH);
      punt = punt+1;
      delay(500);
    
    }
      
  }
  
  if (buton2>900){
    digitalWrite(LEDPIN2, HIGH);
    digitalWrite(LEDPIN3, LOW);
  }
}
