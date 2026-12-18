#define SIGNAL_21_6 D1
#define SIGNAL_10_8 D2

void setup() {
  Serial.begin(115200);
  pinMode(SIGNAL_21_6, OUTPUT);
  pinMode(SIGNAL_10_8, OUTPUT);

  digitalWrite(SIGNAL_21_6, HIGH);
  digitalWrite(SIGNAL_10_8, HIGH);
}
void loop() {
  if(Serial.available()){
    uint8_t receive_data = Serial.read();

    if(receive_data){
      digitalWrite(SIGNAL_21_6, HIGH);
      digitalWrite(SIGNAL_10_8, HIGH);
    }else{
      digitalWrite(SIGNAL_21_6, LOW);
      digitalWrite(SIGNAL_10_8, LOW);
    }
  }
}
