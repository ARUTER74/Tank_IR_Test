// Пины, к которым подключены светодиоды (через резисторы 220–330 Ом)
const int LED1 = 1;
const int LED2 = 2;
const int LED3 = 42;

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
}

void loop() {
  // Включаем 1-й светодиод
  digitalWrite(LED1, HIGH);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
  delay(500); // Пауза 0.5 секунды

  // Включаем 2-й светодиод
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, HIGH);
  digitalWrite(LED3, LOW);
  delay(500);

  // Включаем 3-й светодиод
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, HIGH);
  delay(500);
}
