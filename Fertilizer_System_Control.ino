#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "Robot Wifi";
const char* password = "87654321";

const int R_PWM_FWD = 18;
const int R_PWM_REV = 19;
const int L_PWM_FWD = 25;
const int L_PWM_REV = 26;
const int Pump = 21;

const uint32_t PWM_FREQ = 20000;
const uint8_t PWM_RES = 8;
const int DUTY = 200;

WebServer server(80);
String command;

void setup() {
  Serial.begin(115200);
  pinMode(Pump, OUTPUT);
  digitalWrite(Pump, LOW);

  ledcAttach(R_PWM_FWD, PWM_FREQ, PWM_RES);
  ledcAttach(R_PWM_REV, PWM_FREQ, PWM_RES);
  ledcAttach(L_PWM_FWD, PWM_FREQ, PWM_RES);
  ledcAttach(L_PWM_REV, PWM_FREQ, PWM_RES);

  stopAllPWM();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_handleRoot);
  server.onNotFound(HTTP_handleRoot);
  server.begin();
  Serial.println("Web server started!");
}

void loop() {
  server.handleClient();
  command = server.arg("State");

  if (command == "F") goForward();
  else if (command == "B") goBackward();
  else if (command == "L") turnLeft();
  else if (command == "R") turnRight();
  else if (command == "S") stopRobot();
  else if (command == "W") { digitalWrite(Pump, HIGH); Serial.println("Pump ON"); }
  else if (command == "w") { digitalWrite(Pump, LOW); Serial.println("Pump OFF"); }
}

void HTTP_handleRoot() {
  if (server.hasArg("State")) Serial.println("Command: " + server.arg("State"));
  server.send(200, "text/html", "");
}

void setPWMpin(int pin, int duty) {
  duty = constrain(duty, 0, 255);
  ledcWrite(pin, duty);
}

void stopAllPWM() {
  setPWMpin(R_PWM_FWD, 0);
  setPWMpin(R_PWM_REV, 0);
  setPWMpin(L_PWM_FWD, 0);
  setPWMpin(L_PWM_REV, 0);
}

void goForward() {
  setPWMpin(R_PWM_REV, 0);
  setPWMpin(R_PWM_FWD, DUTY);
  setPWMpin(L_PWM_REV, 0);
  setPWMpin(L_PWM_FWD, DUTY);
  Serial.println("Forward");
}

void goBackward() {
  setPWMpin(R_PWM_FWD, 0);
  setPWMpin(R_PWM_REV, DUTY);
  setPWMpin(L_PWM_FWD, 0);
  setPWMpin(L_PWM_REV, DUTY);
  Serial.println("Backward");
}

void turnRight() {
  setPWMpin(R_PWM_FWD, 0);
  setPWMpin(R_PWM_REV, DUTY);
  setPWMpin(L_PWM_REV, 0);
  setPWMpin(L_PWM_FWD, DUTY);
  Serial.println("Right Turn");
}

void turnLeft() {
  setPWMpin(L_PWM_FWD, 0);
  setPWMpin(L_PWM_REV, DUTY);
  setPWMpin(R_PWM_REV, 0);
  setPWMpin(R_PWM_FWD, DUTY);
  Serial.println("Left Turn");
}

void stopRobot() {
  stopAllPWM();
  Serial.println("Stop");
}
