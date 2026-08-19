/* 
  IR Breakbeam sensor demo!
*/

#define LEDPIN 13

  // Pin 13: Arduino has an LED connected on pin 13
  // Pin 11: Teensy 2.0 has the LED on pin 11
  // Pin  6: Teensy++ 2.0 has the LED on pin 6
  // Pin 13: Teensy 3.0 has the LED on pin 13

#define SENSORPIN 4
#define SENSORPIN2 5
// variables will change:
int sensorState = 0, lastState=0;     
int sensorState2 = 0, lastState2=0;     // variable for reading the pushbutton status

void setup() {
  // initialize the LED pin as an output:
  pinMode(LEDPIN, OUTPUT);
    
  // initialize the sensor pin as an input:
  pinMode(SENSORPIN, INPUT);
  pinMode(SENSORPIN2, INPUT);     
  digitalWrite(SENSORPIN, HIGH); // turn on the pullup
  digitalWrite(SENSORPIN2, HIGH);  
  Serial.begin(9600);
}

void loop(){
  // read the state of the pushbutton value:
  sensorState = digitalRead(SENSORPIN);
  sensorState2 = digitalRead(SENSORPIN2);
  Serial.print("hallo");
  Serial.print(sensorState);
  Serial.print(" - ");
  Serial.println(sensorState2);
  
  // check if the sensor beam is broken
  // if it is, the sensorState is LOW:
  if ((sensorState == LOW) || (sensorState2 == LOW)) {     
    // turn LED on:
    digitalWrite(LEDPIN, HIGH);  
    delay(1000);
    digitalWrite(LEDPIN, LOW); 
    delay(1000);
  } 
  else {
    // turn LED off:
    digitalWrite(LEDPIN, LOW); 
    
  }

}