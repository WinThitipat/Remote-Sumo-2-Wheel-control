#include <WiFi.h>
#include <WebServer.h>

// ===== Motor Pins =====
const int L_IN1 = 26;
const int L_IN2 = 25;
const int R_IN1 = 33;
const int R_IN2 = 32;

// ===== PWM =====
const int PWM_FREQ = 1000;
const int PWM_RES  = 8;     // 0–255
const int SPEED    = 180;

const int CH_L = 0;
const int CH_R = 1;

// ===== WiFi =====
const char* ssid = "ESP32_TANK";
const char* password = "12345678";

WebServer server(80);

// ===== SETUP =====
void setup() {
  Serial.begin(115200);

  // PWM setup (NEW ESP32 CORE)
  ledcAttach(L_IN1, PWM_FREQ, PWM_RES);
  ledcAttach(R_IN1, PWM_FREQ, PWM_RES);

  pinMode(L_IN2, OUTPUT);
  pinMode(R_IN2, OUTPUT);

  stopCar();

  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/LF", leftForward);
  server.on("/LB", leftBackward);
  server.on("/RF", rightForward);
  server.on("/RB", rightBackward);
  server.on("/S", stopCar);

  server.begin();
}

void loop() {
  server.handleClient();
}


// ===== HTML PAGE =====
void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<style>
  body { text-align:center; font-family:sans-serif; }
  .container { display:flex; justify-content:space-around; margin-top:20px; }

  button {
    width:120px; height:55px;
    font-size:16px;
    margin:10px;
    border:none;
    border-radius:10px;
    background:#ddd;
    transition:0.1s;
  }

  button.active {
    background:#4CAF50;
    color:white;
    transform:scale(0.95);
    box-shadow:0 0 15px #4CAF50;
  }
</style>

<script>
function send(cmd){ fetch("/"+cmd); }

function bind(id, cmd){
  const b = document.getElementById(id);

  const press = () => { 
    b.classList.add("active");
    send(cmd);
  };
  const release = () => {
    b.classList.remove("active");
    send("S");
  };

  b.onmousedown = press;
  b.onmouseup = release;
  b.ontouchstart = e => { e.preventDefault(); press(); };
  b.ontouchend = release;
}

window.onload = () => {
  bind("lf","LF");
  bind("lb","LB");
  bind("rf","RF");
  bind("rb","RB");
};
</script>
</head>

<body>
<h2>ESP32 Tank PWM Control</h2>

<div class="container">
  <div>
    <h3>Left Motor</h3>
    <button id="lf">Forward</button>
    <button id="lb">Backward</button>
  </div>

  <div>
    <h3>Right Motor</h3>
    <button id="rf">Forward</button>
    <button id="rb">Backward</button>
  </div>
</div>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}


// ===== Motor Control =====
void leftForward() {
  ledcWrite(L_IN1, SPEED);
  digitalWrite(L_IN2, LOW);
  server.send(200, "text/plain", "LF");
}

void leftBackward() {
  ledcWrite(L_IN1, SPEED);
  digitalWrite(L_IN2, HIGH);
  server.send(200, "text/plain", "LB");
}

void rightForward() {
  ledcWrite(R_IN1, SPEED);
  digitalWrite(R_IN2, LOW);
  server.send(200, "text/plain", "RF");
}

void rightBackward() {
  ledcWrite(R_IN1, SPEED);
  digitalWrite(R_IN2, HIGH);
  server.send(200, "text/plain", "RB");
}

void stopCar() {
  ledcWrite(L_IN1, 0);
  ledcWrite(R_IN1, 0);
  digitalWrite(L_IN2, LOW);
  digitalWrite(R_IN2, LOW);
  server.send(200, "text/plain", "STOP");
}


