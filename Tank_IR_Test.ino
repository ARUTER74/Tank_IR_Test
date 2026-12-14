// Пины управления одним мотором
const int AIN1 = 4;
const int AIN2 = 5;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  
  // Изначально мотор стоит
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
}

void loop() {
  // 1. Вращаем мотор ВПЕРЕД на средней скорости (2 секунды)
  digitalWrite(AIN2, LOW);
  analogWrite(AIN1, 150); // Скорость 150 из 255
  delay(2000);

  // 2. СТОП (1 секунда)
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  delay(1000);

  // 3. Вращаем мотор НАЗАД (2 секунды)
  digitalWrite(AIN1, LOW);
  analogWrite(AIN2, 150);
  delay(2000);

  // 4. СТОП (2 секунды)
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  delay(2000);
}
