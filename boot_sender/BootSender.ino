#include <WiFi.h>
#include <WebServer.h>
#include <esp_now.h>

const char* ssid = "Bestes-BootESP";
const char* password = "E-TechnikOnTop";
WebServer server(80);
uint8_t receiverMAC[] = {0x94, 0xa9, 0x90 ,0x19 ,0x77 ,0xd0};

enum richtungL{LINKS,RECHTS,GERADE};

enum gasL{VORWAERTS,RUECKWAERTS,STOP};


typedef struct struct_message {
    bool hupe;
    gasL gasE;
    richtungL richtungE;
    bool warnBlinker;
} struct_message;
struct_message data; 
void onSend(const uint8_t *receiverMAC, esp_now_send_status_t status) {
    Serial.print("ESP-NOW Sendestatus: ");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Erfolgreich" : "Fehlgeschlagen");
}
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


void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP_STA);

  // Access Point starten
  WiFi.softAP(ssid, password,6);  // SSID & Passwort

  Serial.print("Access Point IP: ");
  Serial.println(WiFi.softAPIP());
  data.warnBlinker = false;
  // ESP-NOW Initialisieren
  if (esp_now_init() != ESP_OK) {
      Serial.println("ESP-NOW konnte nicht gestartet werden!");
      return;
  }
  esp_now_register_send_cb(onSend);
  // Empfänger zu ESP-NOW hinzufügen
  esp_now_peer_info_t peerInfo;
  memcpy(peerInfo.peer_addr, receiverMAC, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
      Serial.println("Fehler beim Hinzufügen des Peers!");
      return;
  }

  // Webserver-Endpunkt definieren
  server.on("/", []() {
      server.send(200, "text/html", MAIN_page);
  });
 // Vorwärts
  server.on("/vorwaerts", []() {
    data.gasE = VORWAERTS;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Vorwärts down");
    server.send(200, "text/html", "Vorwärts down");
  });
  server.on("/stopvorwaerts", []() {
    if(data.gasE == VORWAERTS) data.gasE = STOP;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Vorwärts up, stop");
    server.send(200, "text/html", "Vorwärts stop");
  });
  
  // Rückwärts
  server.on("/rueckwaerts", []() {
    data.gasE = RUECKWAERTS;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Rückwärts down");
    server.send(200, "text/html", "Rückwärts down");
  });
  server.on("/stoprueckwaerts", []() {
    if(data.gasE == RUECKWAERTS) data.gasE = STOP;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Rückwärts up, stop");
    server.send(200, "text/html", "Rückwärts stop");
  });
  
  // Links
  server.on("/links", []() {
    data.richtungE = LINKS;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Links down");
    server.send(200, "text/html", "Links down");
  });
  server.on("/stoplinks", []() {
    if(data.richtungE == LINKS) data.richtungE = GERADE;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Links up, gerade");
    server.send(200, "text/html", "Links stop");
  });
  
  // Rechts
  server.on("/rechts", []() {
    data.richtungE = RECHTS;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Rechts down");
    server.send(200, "text/html", "Rechts down");
  });
  server.on("/stoprechts", []() {
    if(data.richtungE == RECHTS) data.richtungE = GERADE;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Rechts up, gerade");
    server.send(200, "text/html", "Rechts stop");
  });
  server.on("/hupen",[](){
    data.hupe = true;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Hupe an");
    server.send(200,"text/html","Hupe on");

  });
  server.on("/stophupen",[](){
    data.hupe = false;
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Hupe aus");
    server.send(200,"text/html","Hupe off");
  });
  server.on("/warnblinklicht",[](){
   if(data.warnBlinker == true) data.warnBlinker = false;
   else{
    data.warnBlinker = true;
   }
    esp_now_send(receiverMAC, (uint8_t *)&data, sizeof(data));
    Serial.println("Warnblinker");
    Serial.println(data.warnBlinker);
    server.send(200,"text/html","Hupe on");

  });
  // Webserver starten
  server.begin();
}

void loop() {
  server.handleClient();

}
