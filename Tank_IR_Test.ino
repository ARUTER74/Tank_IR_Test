// Список пинов, которые мы хотим проверить (те, что планировали использовать)
int pinsToTest[] = {4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 21};
int numPins = sizeof(pinsToTest) / sizeof(pinsToTest[0]);

void setup() {
  Serial.begin(115200);
  // Настраиваем все пины из списка как выходы
  for (int i = 0; i < numPins; i++) {
    pinMode(pinsToTest[i], OUTPUT);
    digitalWrite(pinsToTest[i], LOW); // Выключаем всё при старте
  }
  Serial.println("Тест пинов начат!");
}

void loop() {
  // Проходим по всем пинам по очереди
  for (int i = 0; i < numPins; i++) {
    int currentPin = pinsToTest[i];
    
    Serial.print("Проверяем пин: ");
    Serial.println(currentPin);

    // Включаем пин
    digitalWrite(currentPin, HIGH);
    delay(500); // Горит 0.5 секунды
    
    // Выключаем пин
    digitalWrite(currentPin, LOW);
    delay(500); // Не горит 0.5 секунды
  }
}
