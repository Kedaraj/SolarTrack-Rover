#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "SolarTrack-Rover";
const char* password = "Rover1234";

WebServer server(80);

// Left BTS7960
#define L_RPWM 25
#define L_LPWM 26

// Right BTS7960
#define R_RPWM 27
#define R_LPWM 14

const int MAX_SPEED = 220;
int motorSpeed = 120;

const int PWM_FREQ = 1000;
const int PWM_RES = 8;

void stopMotors() {
  ledcWrite(L_RPWM, 0);
  ledcWrite(L_LPWM, 0);
  ledcWrite(R_RPWM, 0);
  ledcWrite(R_LPWM, 0);
}

void leftForward() {
  ledcWrite(L_RPWM, motorSpeed);
  ledcWrite(L_LPWM, 0);
}

void leftBackward() {
  ledcWrite(L_RPWM, 0);
  ledcWrite(L_LPWM, motorSpeed);
}

void rightForward() {
  ledcWrite(R_RPWM, motorSpeed);
  ledcWrite(R_LPWM, 0);
}

void rightBackward() {
  ledcWrite(R_RPWM, 0);
  ledcWrite(R_LPWM, motorSpeed);
}

void forward() {
  leftForward();
  rightForward();
}

void backward() {
  leftBackward();
  rightBackward();
}

void left() {
  leftBackward();
  rightForward();
}

void right() {
  leftForward();
  rightBackward();
}

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>SolarTrack Rover</title>

<style>
body{
  background:#111827;
  color:white;
  font-family:Arial;
  text-align:center;
}
button{
  width:100px;
  height:70px;
  margin:8px;
  font-size:22px;
  border-radius:15px;
  border:none;
  background:#0ea5e9;
  color:white;
}
.stop{
  background:red;
}
input{
  width:90%;
}
</style>
</head>

<body>

<h1>SolarTrack Rover</h1>

<h3>Speed: <span id="val">120</span></h3>

<input type="range" min="0" max="220" value="120"
id="speed">

<br><br>

<button onpointerdown="move('forward')" onpointerup="stop()" onpointerleave="stop()">▲</button>

<br>

<button onpointerdown="move('left')" onpointerup="stop()" onpointerleave="stop()">◀</button>

<button class="stop" onclick="stop()">STOP</button>

<button onpointerdown="move('right')" onpointerup="stop()" onpointerleave="stop()">▶</button>

<br>

<button onpointerdown="move('backward')" onpointerup="stop()" onpointerleave="stop()">▼</button>

<script>

const slider = document.getElementById("speed");
const val = document.getElementById("val");

slider.oninput = function(){
  val.innerHTML = this.value;

  fetch("/speed?value=" + this.value);
};

function move(direction){
  fetch("/move?cmd=" + direction);
}

function stop(){
  fetch("/move?cmd=stop");
}

window.onblur = stop;

document.onvisibilitychange = function(){
  if(document.hidden) stop();
};

</script>

</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleMove() {
  String cmd = server.arg("cmd");

  if (cmd == "forward") forward();
  else if (cmd == "backward") backward();
  else if (cmd == "left") left();
  else if (cmd == "right") right();
  else stopMotors();

  server.send(200, "text/plain", "OK");
}

void handleSpeed() {
  if (server.hasArg("value")) {
    motorSpeed = server.arg("value").toInt();
    motorSpeed = constrain(motorSpeed, 0, MAX_SPEED);
  }

  server.send(200, "text/plain", String(motorSpeed));
}

void setup() {
  Serial.begin(115200);

  ledcAttach(L_RPWM, PWM_FREQ, PWM_RES);
  ledcAttach(L_LPWM, PWM_FREQ, PWM_RES);
  ledcAttach(R_RPWM, PWM_FREQ, PWM_RES);
  ledcAttach(R_LPWM, PWM_FREQ, PWM_RES);

  stopMotors();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.print("WiFi IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/move", handleMove);
  server.on("/speed", handleSpeed);

  server.begin();
}

void loop() {
  server.handleClient();
}
