const int AIN1 = 4;
const int AIN2 = 5;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
}

void loop() {
  // Вперед
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  delay(2000);
  
  // Стоп
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  delay(1000);
  
  // Назад
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  delay(2000);
  
  // Стоп
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  delay(1000);
}
