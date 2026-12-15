#include <WiFi.h>
#include <WebServer.h>

// ====== Настройки Wi-Fi ======
const char* ssid = "Tank_Control";
const char* password = "12345678";

WebServer server(80);

// ====== Пины моторов (как в прошлом тесте) ======
const int L_AIN1 = 4;
const int L_AIN2 = 5;
const int L_BIN1 = 6;
const int L_BIN2 = 7;

const int R_AIN1 = 8;
const int R_AIN2 = 9;
const int R_BIN1 = 10;
const int R_BIN2 = 11;

// Функция остановки всех моторов
void stopAll() {
  digitalWrite(L_AIN1, LOW); digitalWrite(L_AIN2, LOW);
  digitalWrite(L_BIN1, LOW); digitalWrite(L_BIN2, LOW);
  digitalWrite(R_AIN1, LOW); digitalWrite(R_AIN2, LOW);
  digitalWrite(R_BIN1, LOW); digitalWrite(R_BIN2, LOW);
}

// Функция движения вперед
void moveForward() {
  digitalWrite(L_AIN2, LOW); digitalWrite(L_BIN2, LOW);
  digitalWrite(R_AIN2, LOW); digitalWrite(R_BIN2, LOW);
  digitalWrite(L_AIN1, HIGH); digitalWrite(L_BIN1, HIGH);
  digitalWrite(R_AIN1, HIGH); digitalWrite(R_BIN1, HIGH);
}

// Функция движения назад
void moveBackward() {
  digitalWrite(L_AIN1, LOW); digitalWrite(L_BIN1, LOW);
  digitalWrite(R_AIN1, LOW); digitalWrite(R_BIN1, LOW);
  digitalWrite(L_AIN2, HIGH); digitalWrite(L_BIN2, HIGH);
  digitalWrite(R_AIN2, HIGH); digitalWrite(R_BIN2, HIGH);
}

// Поворот влево на месте
void turnLeft() {
  digitalWrite(L_AIN1, LOW); digitalWrite(L_BIN1, LOW);
  digitalWrite(R_AIN2, LOW); digitalWrite(R_BIN2, LOW);
  digitalWrite(L_AIN2, HIGH); digitalWrite(L_BIN2, HIGH);
  digitalWrite(R_AIN1, HIGH); digitalWrite(R_BIN1, HIGH);
}

// Поворот вправо на месте
void turnRight() {
  digitalWrite(L_AIN2, LOW); digitalWrite(L_BIN2, LOW);
  digitalWrite(R_AIN1, LOW); digitalWrite(R_BIN1, LOW);
  digitalWrite(L_AIN1, HIGH); digitalWrite(L_BIN1, HIGH);
  digitalWrite(R_AIN2, HIGH); digitalWrite(R_BIN2, HIGH);
}

// Страница с кнопками
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
  <title>Танк</title>
  <style>
    body { background: #111; color: #fff; text-align: center; font-family: Arial; margin: 0; padding: 20px; }
    h1 { font-size: 24px; }
    .grid { display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 10px; max-width: 300px; margin: 20px auto; }
    button { padding: 20px; font-size: 20px; background: #333; color: #fff; border: 2px solid #555; border-radius: 10px; }
    button:active { background: #0f0; color: #000; }
    .stop { background: #a00; border-color: #f00; }
  </style>
</head>
<body>
  <h1>Управление танком</h1>
  <div class="grid">
    <div></div>
    <button onclick="send('F')">▲</button>
    <div></div>
    <button onclick="send('L')">◀</button>
    <button class="stop" onclick="send('S')">■</button>
    <button onclick="send('R')">▶</button>
    <div></div>
    <button onclick="send('B')">▼</button>
    <div></div>
  </div>
  <script>
    function send(cmd) {
      fetch('/' + cmd);
    }
  </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);

  // Настраиваем пины моторов
  pinMode(L_AIN1, OUTPUT); pinMode(L_AIN2, OUTPUT);
  pinMode(L_BIN1, OUTPUT); pinMode(L_BIN2, OUTPUT);
  pinMode(R_AIN1, OUTPUT); pinMode(R_AIN2, OUTPUT);
  pinMode(R_BIN1, OUTPUT); pinMode(R_BIN2, OUTPUT);
  stopAll();

  // Запускаем Wi-Fi точку доступа
  WiFi.softAP(ssid, password);
  Serial.println("Wi-Fi AP запущена");
  Serial.print("IP адрес: ");
  Serial.println(WiFi.softAPIP());

  // Обработчики команд
  server.on("/", []() {
    server.send(200, "text/html", index_html);
  });
  server.on("/F", []() { moveForward(); server.send(200, "text/plain", "OK"); });
  server.on("/B", []() { moveBackward(); server.send(200, "text/plain", "OK"); });
  server.on("/L", []() { turnLeft(); server.send(200, "text/plain", "OK"); });
  server.on("/R", []() { turnRight(); server.send(200, "text/plain", "OK"); });
  server.on("/S", []() { stopAll(); server.send(200, "text/plain", "OK"); });

  server.begin();
  Serial.println("HTTP сервер запущен");
}

void loop() {
  server.handleClient();
}
