#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

const char* ssid = "Tank_Control";
const char* password = "12345678";

WebServer server(80);

// Моторы (левый борт)
const int L_AIN1 = 4;
const int L_AIN2 = 5;
const int L_BIN1 = 6;
const int L_BIN2 = 7;

// Моторы (правый борт)
const int R_AIN1 = 8;
const int R_AIN2 = 9;
const int R_BIN1 = 10;
const int R_BIN2 = 11;

// Сервы
Servo servoPan;
Servo servoTilt;
const int PAN_PIN = 12;
const int TILT_PIN = 13;

int panAngle = 90;
int tiltAngle = 90;

// Скорость моторов (70% от 255)
const int MOTOR_SPEED = 180;

void stopAll() {
  analogWrite(L_AIN1, 0); analogWrite(L_AIN2, 0);
  analogWrite(L_BIN1, 0); analogWrite(L_BIN2, 0);
  analogWrite(R_AIN1, 0); analogWrite(R_AIN2, 0);
  analogWrite(R_BIN1, 0); analogWrite(R_BIN2, 0);
}

void moveForward() {
  digitalWrite(L_AIN2, LOW); digitalWrite(L_BIN2, LOW);
  digitalWrite(R_AIN2, LOW); digitalWrite(R_BIN2, LOW);
  analogWrite(L_AIN1, MOTOR_SPEED); analogWrite(L_BIN1, MOTOR_SPEED);
  analogWrite(R_AIN1, MOTOR_SPEED); analogWrite(R_BIN1, MOTOR_SPEED);
}

void moveBackward() {
  digitalWrite(L_AIN1, LOW); digitalWrite(L_BIN1, LOW);
  digitalWrite(R_AIN1, LOW); digitalWrite(R_BIN1, LOW);
  analogWrite(L_AIN2, MOTOR_SPEED); analogWrite(L_BIN2, MOTOR_SPEED);
  analogWrite(R_AIN2, MOTOR_SPEED); analogWrite(R_BIN2, MOTOR_SPEED);
}

void turnLeft() {
  digitalWrite(L_AIN1, LOW); digitalWrite(L_BIN1, LOW);
  digitalWrite(R_AIN2, LOW); digitalWrite(R_BIN2, LOW);
  analogWrite(L_AIN2, MOTOR_SPEED); analogWrite(L_BIN2, MOTOR_SPEED);
  analogWrite(R_AIN1, MOTOR_SPEED); analogWrite(R_BIN1, MOTOR_SPEED);
}

void turnRight() {
  digitalWrite(L_AIN2, LOW); digitalWrite(L_BIN2, LOW);
  digitalWrite(R_AIN1, LOW); digitalWrite(R_BIN1, LOW);
  analogWrite(L_AIN1, MOTOR_SPEED); analogWrite(L_BIN1, MOTOR_SPEED);
  analogWrite(R_AIN2, MOTOR_SPEED); analogWrite(R_BIN2, MOTOR_SPEED);
}

// Тест серв (не блокирует сервер)
void testServos() {
  for (int i = 0; i <= 180; i += 5) {
    servoPan.write(i);
    servoTilt.write(i);
    delay(30);
    server.handleClient();
  }
  for (int i = 180; i >= 0; i -= 5) {
    servoPan.write(i);
    servoTilt.write(i);
    delay(30);
    server.handleClient();
  }
  panAngle = 90;
  tiltAngle = 90;
  servoPan.write(90);
  servoTilt.write(90);
}

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
  <title>Танк</title>
  <style>
    body { background: #111; color: #fff; text-align: center; font-family: Arial; margin: 0; padding: 15px; }
    h2 { font-size: 20px; margin: 10px; }
    .grid { display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 8px; max-width: 280px; margin: 10px auto; }
    button { padding: 18px; font-size: 18px; background: #333; color: #fff; border: 2px solid #555; border-radius: 10px; }
    button:active { background: #0f0; color: #000; }
    .stop { background: #a00; border-color: #f00; }
    .test { background: #06c; border-color: #09f; }
    .servo { display: flex; justify-content: center; gap: 10px; margin: 10px; }
    .servo button { padding: 12px 20px; font-size: 16px; }
  </style>
</head>
<body>
  <h2>🚗 Моторы (70%)</h2>
  <div class="grid">
    <div></div><button onclick="send('F')">▲</button><div></div>
    <button onclick="send('L')">◀</button>
    <button class="stop" onclick="send('S')">■</button>
    <button onclick="send('R')">▶</button>
    <div></div><button onclick="send('B')">▼</button><div></div>
  </div>

  <h2>🎯 Башня</h2>
  <div class="servo">
    <button onclick="send('PL')">◀ Влево</button>
    <button onclick="send('PC')">Центр</button>
    <button onclick="send('PR')">Вправо ▶</button>
  </div>
  <div class="servo">
    <button onclick="send('TU')">▲ Вверх</button>
    <button onclick="send('TD')">▼ Вниз</button>
  </div>
  <div class="servo">
    <button class="test" onclick="send('STEST')">🔄 Тест серв</button>
  </div>

  <script>
    function send(cmd) { fetch('/' + cmd); }
  </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);

  pinMode(L_AIN1, OUTPUT); pinMode(L_AIN2, OUTPUT);
  pinMode(L_BIN1, OUTPUT); pinMode(L_BIN2, OUTPUT);
  pinMode(R_AIN1, OUTPUT); pinMode(R_AIN2, OUTPUT);
  pinMode(R_BIN1, OUTPUT); pinMode(R_BIN2, OUTPUT);
  stopAll();

  servoPan.attach(PAN_PIN);
  servoTilt.attach(TILT_PIN);
  servoPan.write(90);
  servoTilt.write(90);

  WiFi.softAP(ssid, password);
  Serial.print("IP: "); Serial.println(WiFi.softAPIP());

  server.on("/", []() { server.send(200, "text/html", index_html); });
  server.on("/F", []() { moveForward(); server.send(200, "text/plain", "OK"); });
  server.on("/B", []() { moveBackward(); server.send(200, "text/plain", "OK"); });
  server.on("/L", []() { turnLeft(); server.send(200, "text/plain", "OK"); });
  server.on("/R", []() { turnRight(); server.send(200, "text/plain", "OK"); });
  server.on("/S", []() { stopAll(); server.send(200, "text/plain", "OK"); });

  server.on("/PL", []() { panAngle = max(0, panAngle - 10); servoPan.write(panAngle); server.send(200, "text/plain", "OK"); });
  server.on("/PR", []() { panAngle = min(180, panAngle + 10); servoPan.write(panAngle); server.send(200, "text/plain", "OK"); });
  server.on("/PC", []() { panAngle = 90; servoPan.write(90); server.send(200, "text/plain", "OK"); });
  server.on("/TU", []() { tiltAngle = min(180, tiltAngle + 10); servoTilt.write(tiltAngle); server.send(200, "text/plain", "OK"); });
  server.on("/TD", []() { tiltAngle = max(0, tiltAngle - 10); servoTilt.write(tiltAngle); server.send(200, "text/plain", "OK"); });
  server.on("/STEST", []() { testServos(); server.send(200, "text/plain", "OK"); });

  server.begin();
}

void loop() {
  server.handleClient();
}
