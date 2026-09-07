// digital
#define CONVEYOR_PIN 13
#define CONVEYOR_ALARM 12


void setup() {
  pinMode(CONVEYOR_PIN, OUTPUT);
  pinMode(CONVEYOR_ALARM, OUTPUT);

  Serial.begin(9600);
  
  digitalWrite(CONVEYOR_PIN, HIGH);
  digitalWrite(CONVEYOR_ALARM, LOW);
}

void loop() {
  Serial.println("Start");
  Serial.println("11 HIGH");
  digitalWrite(CONVEYOR_PIN, HIGH);
  delay(2000);

  Serial.println("11 LOW");
  digitalWrite(CONVEYOR_PIN, LOW);
  delay(2000);

  Serial.println("11 ALARM");
  digitalWrite(CONVEYOR_PIN, HIGH);
  digitalWrite(CONVEYOR_ALARM, HIGH);
  delay(2000);

  Serial.println("11 HIGH");
  digitalWrite(CONVEYOR_PIN, HIGH);
  digitalWrite(CONVEYOR_ALARM, LOW);
  delay(2000);
}
