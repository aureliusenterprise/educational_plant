// digital
#define CONVEYOR_PIN 11
#define FEEDER_PIN 12
#define SENSORPIN1 4
#define SENSORPIN2 5

// analog
#define SENSORPIN3 A5
#define START_PIN A4

// states
#define NOT_STARTED 0
#define START 1
#define FEED_START 10
#define FEED_RUN 11
#define TRANSPORT1 20
#define TRANSPORT_START 21
#define DRILL 30
#define TRANSPORT2 40
#define PRESS 50
#define TRANSPORT3 60

bool DEBUG = true;
int state = NOT_STARTED;
unsigned long startTime = 0;

void setup() {
  pinMode(CONVEYOR_PIN, OUTPUT);
  pinMode(FEEDER_PIN, OUTPUT);

  // light barriers
  pinMode(SENSORPIN1, INPUT);
  pinMode(SENSORPIN2, INPUT);  

  // feeder sensor
  pinMode(SENSORPIN3, INPUT_PULLUP);
  // start button
  pinMode(START_PIN, INPUT_PULLUP);

  Serial.begin(9600);

  digitalWrite(CONVEYOR_PIN, HIGH);
  digitalWrite(FEEDER_PIN, HIGH);
}

// checks whether the start button has been pressed
int check_start() {
  int button1 = analogRead(START_PIN);
  bool ret = NOT_STARTED;
  if (button1 < 600) {
    ret = START;
    if (DEBUG){
      Serial.println("start button pressed");
    }
  }
  return ret;
}

void empty_belt(){
  digitalWrite(CONVEYOR_PIN, LOW);
  delay(5000);
  digitalWrite(CONVEYOR_PIN, HIGH);
}

// handle the feeder
int op_feed(){
  int ret = state;
  int button_feeder = analogRead(SENSORPIN3);
  Serial.println(button_feeder);
  Serial.println(state);
    
  if (state == FEED_START){
    digitalWrite(FEEDER_PIN, LOW);
    // wait a second to move move the feeder to free the switch
    startTime = millis();  // record the time "now"
    ret = FEED_RUN;
  }
  unsigned long elapsed = millis() - startTime;

  if ((button_feeder >600) && (elapsed >= 1000)){ // 1000 ms = 1 seconds
      digitalWrite(FEEDER_PIN, HIGH);
      ret = TRANSPORT_START;
    }
  return ret;
}

int op_transport(){
  if (state == TRANSPORT_START){
    digitalWrite(CONVEYOR_PIN, LOW);
    startTime = millis();  // record the time "now"
  // } else {
  //   Serial.print("LB1: ");
  //   Serial.print(digitalRead(SENSORPIN1));
  //   Serial.print("  LB2: ");
  //   Serial.println(digitalRead(SENSORPIN2));
  }
  unsigned long elapsed = millis() - startTime;

  int ret = TRANSPORT1;
  if (elapsed >= 5000) {  // 5000 ms = 5 seconds
    Serial.println("5 seconds have passed!");
    digitalWrite(CONVEYOR_PIN, HIGH);
    ret = NOT_STARTED;
  } 
  return ret;
}


void loop() {
  switch (state) {
    case NOT_STARTED:
      state = check_start();
      break;
    case START:
      empty_belt();
      state = FEED_START;
    break;
    case FEED_START:
    case FEED_RUN:
      state = op_feed();
      break;
    case TRANSPORT_START:
    case TRANSPORT1:
    case TRANSPORT2:
    case TRANSPORT3:
      state = op_transport();
      break;
  }
  //   if (DEBUG){
  //     Serial.print("state: ");
  //     Serial.println(state);
  
  // }
 
}