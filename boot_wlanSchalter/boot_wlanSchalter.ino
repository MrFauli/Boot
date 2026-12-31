#include <ESP32Servo.h> 
#include <WiFi.h>
#include <WebServer.h>
#include <esp_now.h>
// Wlan Passwort
const char* ssid = "Bestes-Boot";
const char* password = "E-TechnikOnTop";

WebServer server(80);

// RC Ausgänge
int linkeTaste = 12;
int rechteTaste = 11;
int ruckwaerts = 10;
int vorwaerts = 9 ;

// motor /servo
int motor1 = 5;
int motor2 = 6; 
Servo servo;
int servoPos = 7 ;

int buzzer = 13;

int scheinwerfer = 17 ;
int ruckfahrLicht = 15 ;

bool rechtsAbbiegen = false ;
bool linksAbbiegen = false ;
bool ruckwaertsFahren = false ;
bool ruckwaertsLicht = true;
bool warnblinkLicht = false;
int linksLicht = 18 ;
int rechtsLicht = 16;

bool warnblinker = false;
void hupeAktivieren(bool toogle){
  (toogle == true) ? digitalWrite(buzzer,HIGH) : digitalWrite(buzzer,LOW);
  Serial.println("JA!");
}
unsigned long ruckwaertsZeit = 0;
unsigned long warnblinkZeit = 0;
void lichtSteuern(){
  unsigned long currentMillis = millis();
  if(warnblinker){
    if(warnblinkZeit == 0) warnblinkZeit = currentMillis;
    if(currentMillis-warnblinkZeit > 500){
      warnblinkZeit = currentMillis;
      warnblinkLicht = !warnblinkLicht;
      digitalWrite(rechtsLicht,warnblinkLicht);
      digitalWrite(linksLicht,warnblinkLicht);
      digitalWrite(ruckfahrLicht,warnblinkLicht);
      digitalWrite(scheinwerfer,warnblinkLicht);
      Serial.println("Blinkt...");
    }
  }


  else if(ruckwaertsFahren){
    if(ruckwaertsZeit == 0) ruckwaertsZeit = currentMillis;
    if(currentMillis - ruckwaertsZeit > 500){
      ruckwaertsZeit = currentMillis;
      ruckwaertsLicht = !ruckwaertsLicht;
      Serial.println("BlinktRUck....");
      digitalWrite(ruckfahrLicht,ruckwaertsLicht);
    }}
  else{

    ruckwaertsZeit = 0;
    ruckwaertsLicht = true;

    warnblinkZeit = 0;
    digitalWrite(rechtsLicht,rechtsAbbiegen);
    digitalWrite(linksLicht,linksAbbiegen);
    digitalWrite(ruckfahrLicht,ruckwaertsLicht);

    digitalWrite(scheinwerfer,HIGH);


}}
enum richtungL{LINKS,RECHTS,GERADE};
richtungL richtung = GERADE;
enum gasL{VORWAERTS,RUECKWAERTS,STOP};
gasL gas = STOP;

typedef struct struct_message {
    bool hupe;
    gasL gasE;
    richtungL richtungE;
} struct_message;
struct_message data; 
int servoRichtung = 90;
void onReceive(const esp_now_recv_info* info, const uint8_t* incomingData, int len)  {
    memcpy(&data, incomingData, sizeof(data));
    richtung = data.richtungE;
    gas = data.gasE;
    hupeAktivieren(data.hupe);
}
bool fernbedienung = false;
// HTML-Seite im Controller-Design: D-Pad mit Pfeiltasten und ein separater Wechsel-Button
const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>RC-Boot Steuerung</title>
  <meta name="viewport" content="width=device-width, initial-scale=1.0" charset="UTF-8">

  <style>
    body {
      
      -webkit-user-select: none; /* Safari */
      -moz-user-select: none; /* Firefox */
      -ms-user-select: none; /* Internet Explorer/Edge */
      user-select: none; /* Standard */
      background: #222;
      color: #fff;
      font-family: sans-serif;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      height: 100vh;
      margin: 0;
    }
    .controller {
      display: flex;
      flex-direction: row;
      gap: 30px;
      align-items: center;
    }
    .dpad {
      display: grid;
      grid-template-columns: 80px 80px 80px;
      grid-template-rows: 80px 80px 80px;
      gap: 10px;
    }
    .dpad button {
      background: #444;
      border: none;
      color: #fff;
      font-size: 2em;
      border-radius: 10px;
      width: 80px;
      height: 80px;
    }
    .action-buttons {
      display: flex;
      flex-direction: column;
      gap: 20px;
      justify-content: center;
    }
    .action-buttons button {
      background: #555;
      border: none;
      color: #fff;
      font-size: 1.5em;
      border-radius: 10px;
      width: 100px;
      height: 60px;
    }
    /* Position der D-Pad-Tasten */
    .dpad .up { grid-column: 2; grid-row: 1; }
    .dpad .left { grid-column: 1; grid-row: 2; }
    .dpad .right { grid-column: 3; grid-row: 2; }
    .dpad .down { grid-column: 2; grid-row: 3; }
  </style>
</head>
<body>
  <div class="controller">
    <div class="dpad">
      <button class="up" 
              onmousedown="buttonDown('vorwaerts')"
              onmouseup="buttonUp('vorwaerts')"
              ontouchstart="buttonDown('vorwaerts')" b   
              ontouchend="buttonUp('vorwaerts')">&uarr;</button>
      <button class="left" 
              onmousedown="buttonDown('links')"
              onmouseup="buttonUp('links')"
              ontouchstart="buttonDown('links')"
              ontouchend="buttonUp('links')">&larr;</button>
      <button class="right" 
              onmousedown="buttonDown('rechts')"
              onmouseup="buttonUp('rechts')"
              ontouchstart="buttonDown('rechts')"
              ontouchend="buttonUp('rechts')">&rarr;</button>
      <button class="down" 
              onmousedown="buttonDown('rueckwaerts')"
              onmouseup="buttonUp('rueckwaerts')"
              ontouchstart="buttonDown('rueckwaerts')"
              ontouchend="buttonUp('rueckwaerts')">&darr;</button>
    </div>
    <div class="action-buttons">
      <button id="hupen"
              onmousedown="buttonDown('hupen')"
              onmouseup="buttonUp('hupen')"
              ontouchstart="buttonDown('hupen')"
              ontouchend="buttonUp('hupen')">
        📢
      </button>
      <button id="warnblinker"
              onmousedown="buttonDown('warnblinklicht')"
              onmouseup="buttonUp('warnblinklicht')"
              ontouchstart="buttonDown('warnblinklicht')"
              ontouchend="buttonUp('warnblinklicht')">
        ⚠️
      </button>
    </div>
  </div>

  <script>
    // Speichert, welche Buttons aktuell gedrückt sind
    let activeButtons = {};
    function buttonDown(action) {
      if (!activeButtons[action]) {
        activeButtons[action] = true;
        sendCommand(action, "down");
      }
    }
    function buttonUp(action) {
      if (activeButtons[action]) {
        activeButtons[action] = false;
        sendCommand(action, "up");
      }
    }
    function sendCommand(action, eventType) {
      let url = "/" + action;
      if(eventType === "up"){
        // Beim Loslassen wird "/stop[Aktion]" gesendet
        url = "/stop" + action;
      }
      var xhr = new XMLHttpRequest();
      xhr.open("GET", url, true);
      xhr.send();
    }
  </script>
</body>
</html>
)=====";

int wlanSchalter = 46;
//sonstiges
void EspNowStart(){
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
        Serial.println("ESP-NOW konnte nicht initialisiert werden");
        return;
    }
  server.stop();
  esp_now_register_recv_cb(onReceive);
}
void wlanWebsite(){
 WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid,password,6);

  Serial.println("Verbunden!");
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());
 
  server.on("/", []() {
    server.send_P(200, "text/html", MAIN_page);
  });

  // Vorwärts
  server.on("/vorwaerts", []() {
    gas = VORWAERTS;
    Serial.println("Vorwärts down");
    server.send(200, "text/html", "Vorwärts down");
  });
  server.on("/stopvorwaerts", []() {
    if(gas == VORWAERTS) gas = STOP;
    Serial.println("Vorwärts up, stop");
    server.send(200, "text/html", "Vorwärts stop");
  });
  
  // Rückwärts
  server.on("/rueckwaerts", []() {
    gas = RUECKWAERTS;
    Serial.println("Rückwärts down");
    server.send(200, "text/html", "Rückwärts down");
  });
  server.on("/stoprueckwaerts", []() {
    if(gas == RUECKWAERTS) gas = STOP;
    Serial.println("Rückwärts up, stop");
    server.send(200, "text/html", "Rückwärts stop");
  });
  
  // Links
  server.on("/links", []() {
    richtung = LINKS;
    Serial.println("Links down");
    server.send(200, "text/html", "Links down");
  });
  server.on("/stoplinks", []() {
    if(richtung == LINKS) richtung = GERADE;
    Serial.println("Links up, gerade");
    server.send(200, "text/html", "Links stop");
  });
  
  // Rechts
  server.on("/rechts", []() {
    richtung = RECHTS;
    Serial.println("Rechts down");
    server.send(200, "text/html", "Rechts down");
  });
  server.on("/stoprechts", []() {
    if(richtung == RECHTS) richtung = GERADE;
    Serial.println("Rechts up, gerade");
    server.send(200, "text/html", "Rechts stop");
  });
  server.on("/hupen",[](){
    hupeAktivieren(true);
    Serial.println("Hupe an");
    server.send(200,"text/html","Hupe on");

  });
  server.on("/stophupen",[](){

    hupeAktivieren(false);
    Serial.println("Hupe aus");
    server.send(200,"text/html","Hupe off");
  });
    server.on("/warnblinklicht",[](){
    Serial.println("Warnblinklicht:");
    warnblinker = !warnblinker;
    Serial.println(warnblinker);
    server.send(200,"text/html","Hupe on");

  });

  // Wechseln des Steuerungsmodus

  server.begin();
}
void setup() {
  Serial.begin(115200);
  pinMode(linkeTaste, INPUT_PULLUP);
  pinMode(rechteTaste, INPUT_PULLUP);
  pinMode(vorwaerts, INPUT_PULLUP);
  pinMode(ruckwaerts, INPUT_PULLUP);
  pinMode(motor1,OUTPUT);
  pinMode(motor2,OUTPUT);

  servo.setPeriodHertz(50);// Standard 50hz servo
  servo.attach(servoPos, 500, 2400);  
  servo.write(90);
  pinMode(scheinwerfer,OUTPUT);

  pinMode(rechtsLicht,OUTPUT);
  pinMode(linksLicht,OUTPUT);
  pinMode(ruckfahrLicht,OUTPUT);
  pinMode(buzzer,OUTPUT);
  pinMode(wlanSchalter, INPUT_PULLUP);
  if(digitalRead(wlanSchalter)== LOW){
    EspNowStart();
  }
  else{
    wlanWebsite();
  }


}
void loop() {
  lichtSteuern();
  if (WiFi.getMode() == WIFI_AP) {
    server.handleClient();
  }


  if(digitalRead(vorwaerts) == LOW && digitalRead(ruckwaerts) !=LOW){
    gas = VORWAERTS;
    fernbedienung = true;}
  else if(digitalRead(vorwaerts)!=LOW && digitalRead(ruckwaerts)== LOW){
    gas = RUECKWAERTS;  
    fernbedienung = true;}
  else if(digitalRead(vorwaerts)!=LOW  && digitalRead(ruckwaerts)!=LOW && fernbedienung == true) gas = STOP;
  //richtung bestimmen
  if(digitalRead(linkeTaste) == LOW && digitalRead(rechteTaste)!=LOW) {
    richtung = LINKS;
    fernbedienung = true;}
  else if(digitalRead(linkeTaste)!=LOW && digitalRead(rechteTaste)== LOW){
    richtung = RECHTS; 
    fernbedienung = true;}
  else if(digitalRead(linkeTaste)!=LOW && digitalRead(rechteTaste) !=LOW && fernbedienung == true) richtung = GERADE;
  if(digitalRead(linkeTaste)!=LOW && digitalRead(rechteTaste) && digitalRead(vorwaerts)!=LOW  && digitalRead(ruckwaerts)!=LOW) fernbedienung = false;

  switch(gas) {
    case VORWAERTS:
      digitalWrite(motor1, HIGH);
      digitalWrite(motor2, LOW);
      ruckwaertsFahren = false;
      Serial.println("Gas");
      break;
    case RUECKWAERTS:
      digitalWrite(motor1, LOW);
      digitalWrite(motor2, HIGH);
      ruckwaertsFahren = true;
      Serial.println("Rucke");
      break;
    case STOP:
      digitalWrite(motor1,LOW);
      digitalWrite(motor2,LOW);
      ruckwaertsFahren = false;

      break;
  }
  switch(richtung){
    case LINKS:
      if(servoRichtung != 45) servo.write(45);
      servoRichtung = 45;
      Serial.println("LINKS");
      linksAbbiegen = true;
      rechtsAbbiegen = false;
      break;
    case RECHTS:
      if(servoRichtung != 135) servo.write(135);
      servoRichtung = 135;
      linksAbbiegen = false;
      rechtsAbbiegen = true;
      Serial.println("Rechts");
      break;
    case GERADE: 
      if(servoRichtung!=90)servo.write(90);
      servoRichtung = 90;
      linksAbbiegen = false;
      rechtsAbbiegen = false;
      break;


}}
