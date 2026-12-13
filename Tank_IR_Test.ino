#include <ESP32Servo.h>

Servo myservo;

void setup() {
  // Подключаем серву к пину 13
  myservo.attach(13);
  // Даем серве время на инициализацию
  delay(1000);
  // Ставим в среднее положение (90 градусов)
  myservo.write(90); 
  delay(1000);
}

void loop() {
  // Плавно поворачиваем от 0 до 180
  for (int pos = 0; pos <= 180; pos += 1) {
    myservo.write(pos);
    delay(15);
  }
  // Плавно возвращаемся от 180 до 0
  for (int pos = 180; pos >= 0; pos -= 1) {
    myservo.write(pos);
    delay(15);
  }
}
