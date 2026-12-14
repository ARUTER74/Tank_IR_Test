// Пины управления мотором (убедитесь, что они не заняты камерой или PSRAM)
const int AIN1 = 4;
const int AIN2 = 5;

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);

  // Изначально мотор стоит
  analogWrite(AIN1, 0);
  analogWrite(AIN2, 0);
}

void loop() {
  // 1. Вращаем мотор ВПЕРЕД на средней скорости (2 секунды)
  analogWrite(AIN2, 0);
  analogWrite(AIN1, 150); // Скорость 150 из 255
  delay(2000);

  // 2. СТОП (1 секунда)
  analogWrite(AIN1, 0);
  analogWrite(AIN2, 0);
  delay(1000);

  // 3. Вращаем мотор НАЗАД (2 секунды)
  analogWrite(AIN1, 0);
  analogWrite(AIN2, 150);
  delay(2000);

  // 4. СТОП (2 секунды)
  analogWrite(AIN1, 0);
  analogWrite(AIN2, 0);
  delay(2000);
}
