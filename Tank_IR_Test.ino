// Пины для левого борта (Драйвер 1)
const int L_IN1 = 4;
const int L_IN2 = 5;
const int L_BIN1 = 6;
const int L_BIN2 = 7;

// Пины для правого борта (Драйвер 2)
const int R_IN1 = 8;
const int R_IN2 = 9;
const int R_BIN1 = 10;
const int R_BIN2 = 11;

void setup() {
  // Настраиваем все пины как выходы
  pinMode(L_IN1, OUTPUT);
  pinMode(L_IN2, OUTPUT);
  pinMode(L_BIN1, OUTPUT);
  pinMode(L_BIN2, OUTPUT);
  
  pinMode(R_IN1, OUTPUT);
  pinMode(R_IN2, OUTPUT);
  pinMode(R_BIN1, OUTPUT);
  pinMode(R_BIN2, OUTPUT);
}

void loop() {
  // 1. ЕДЕМ ВПЕРЕД (2 секунды, скорость 200 из 255)
  digitalWrite(L_IN2, LOW);
  digitalWrite(L_BIN2, LOW);
  digitalWrite(R_IN2, LOW);
  digitalWrite(R_BIN2, LOW);
  
  analogWrite(L_IN1, 200); // Левый борт вперед
  analogWrite(L_BIN1, 200); // Левый борт вперед
  analogWrite(R_IN1, 200); // Правый борт вперед
  analogWrite(R_BIN1, 200); // Правый борт вперед
  delay(2000);

  // 2. СТОИМ (1 секунда)
  analogWrite(L_IN1, 0); analogWrite(L_BIN1, 0);
  analogWrite(R_IN1, 0); analogWrite(R_BIN1, 0);
  delay(1000);

  // 3. ЕДЕМ НАЗАД (2 секунды)
  digitalWrite(L_IN1, LOW);
  digitalWrite(L_BIN1, LOW);
  digitalWrite(R_IN1, LOW);
  digitalWrite(R_BIN1, LOW);
  
  analogWrite(L_IN2, 200); // Левый борт назад
  analogWrite(L_BIN2, 200); 
  analogWrite(R_IN2, 200); // Правый борт назад
  analogWrite(R_BIN2, 200); 
  delay(2000);

  // 4. СТОИМ (1 секунда)
  analogWrite(L_IN2, 0); analogWrite(L_BIN2, 0);
  analogWrite(R_IN2, 0); analogWrite(R_BIN2, 0);
  delay(1000);

  // 5. ПОВОРОТ НА МЕСТЕ (ВЛЕВО) (2 секунды)
  // Левый борт назад, правый борт вперед
  digitalWrite(L_IN1, LOW); digitalWrite(L_BIN1, LOW);
  digitalWrite(R_IN2, LOW); digitalWrite(R_BIN2, LOW);
  
  analogWrite(L_IN2, 150); // Левый назад
  analogWrite(L_BIN2, 150);
  analogWrite(R_IN1, 150); // Правый вперед
  analogWrite(R_BIN1, 150);
  delay(2000);

  // 6. СТОИМ (3 секунды)
  analogWrite(L_IN2, 0); analogWrite(L_BIN2, 0);
  analogWrite(R_IN1, 0); analogWrite(R_BIN1, 0);
  delay(3000);
}
