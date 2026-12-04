/*
 * ESP-12F (ESP8266MOD) WiFi bridge for Nanit Ground Drone
 *
 * Wiring to Nanit Port 11:
 *   Nanit P11_1 (TX / Serial3) → ESP RX
 *   Nanit P11_2 (RX / Serial3) → ESP TX
 *   GND ↔ GND, power ESP at 3.3V
 *
 * Creates SoftAP "GroundDrone" and TCP server on port 4210.
 * Bidirectionally bridges TCP clients ↔ UART to Nanit.
 *
 * Local setup commands (over UART or TCP, prefixed):
 *   WIFI,AP,<ssid>,<pass>
 *   WIFI,STA,<ssid>,<pass>
 *   WIFI,INFO
 */

#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <WiFiServer.h>
#include "config.h"

WiFiServer server(TCP_PORT);
WiFiClient clients[MAX_CLIENTS];

String uartBuf;
String netBuf[MAX_CLIENTS];

static void blink(int times) {
  for (int i = 0; i < times; ++i) {
    digitalWrite(STATUS_LED_PIN, LOW);
    delay(80);
    digitalWrite(STATUS_LED_PIN, HIGH);
    delay(80);
  }
}

static void broadcastToClients(const String &line) {
  for (int i = 0; i < MAX_CLIENTS; ++i) {
    if (clients[i] && clients[i].connected()) {
      clients[i].println(line);
    }
  }
}

static void sendToNanit(const String &line) {
  Serial.println(line);
}

static void handleWifiCommand(const String &line, Print &reply) {
  // WIFI,INFO
  if (line.equalsIgnoreCase("WIFI,INFO")) {
    reply.print("WIFI,AP,");
    reply.print(WiFi.softAPSSID());
    reply.print(',');
    reply.print(WiFi.softAPIP());
    reply.print(",STA,");
    reply.print(WiFi.SSID());
    reply.print(',');
    reply.println(WiFi.localIP());
    return;
  }

  // WIFI,AP,<ssid>,<pass>
  if (line.startsWith("WIFI,AP,") || line.startsWith("wifi,ap,")) {
    int c1 = line.indexOf(',');
    int c2 = line.indexOf(',', c1 + 1);
    int c3 = line.indexOf(',', c2 + 1);
    if (c3 < 0) {
      reply.println("ERR,bad_args,WIFI,AP");
      return;
    }
    String ssid = line.substring(c2 + 1, c3);
    String pass = line.substring(c3 + 1);
    WiFi.softAP(ssid.c_str(), pass.length() >= 8 ? pass.c_str() : AP_PASSWORD);
    reply.print("OK,AP,");
    reply.println(WiFi.softAPIP());
    return;
  }

  // WIFI,STA,<ssid>,<pass>
  if (line.startsWith("WIFI,STA,") || line.startsWith("wifi,sta,")) {
    int c1 = line.indexOf(',');
    int c2 = line.indexOf(',', c1 + 1);
    int c3 = line.indexOf(',', c2 + 1);
    if (c3 < 0) {
      reply.println("ERR,bad_args,WIFI,STA");
      return;
    }
    String ssid = line.substring(c2 + 1, c3);
    String pass = line.substring(c3 + 1);
    WiFi.begin(ssid.c_str(), pass.c_str());
    reply.println("OK,STA_CONNECTING");
    return;
  }

  // Not a WIFI command → forward to Nanit
  sendToNanit(line);
}

static void acceptClients() {
  WiFiClient incoming = server.accept();
  if (!incoming) return;

  for (int i = 0; i < MAX_CLIENTS; ++i) {
    if (!clients[i] || !clients[i].connected()) {
      clients[i] = incoming;
      clients[i].setNoDelay(true);
      netBuf[i] = "";
      clients[i].println("OK,ESP_BRIDGE");
      clients[i].print("WIFI,AP,");
      clients[i].print(WiFi.softAPIP());
      clients[i].println();
      blink(2);
      return;
    }
  }
  incoming.println("ERR,busy");
  incoming.stop();
}

static void pollClient(int idx) {
  if (!clients[idx] || !clients[idx].connected()) {
    if (clients[idx]) clients[idx].stop();
    return;
  }

  while (clients[idx].available()) {
    char c = (char)clients[idx].read();
    if (c == '\r') continue;
    if (c == '\n') {
      String line = netBuf[idx];
      netBuf[idx] = "";
      line.trim();
      if (line.length() == 0) continue;
      if (line.startsWith("WIFI,") || line.startsWith("wifi,")) {
        handleWifiCommand(line, clients[idx]);
      } else {
        sendToNanit(line);
      }
    } else if (netBuf[idx].length() < 160) {
      netBuf[idx] += c;
    } else {
      netBuf[idx] = "";
    }
  }
}

static void pollUart() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      String line = uartBuf;
      uartBuf = "";
      line.trim();
      if (line.length() == 0) continue;
      if (line.startsWith("WIFI,") || line.startsWith("wifi,")) {
        handleWifiCommand(line, Serial);
      } else {
        broadcastToClients(line);
      }
    } else if (uartBuf.length() < 200) {
      uartBuf += c;
    } else {
      uartBuf = "";
    }
  }
}

void setup() {
  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, HIGH);

  Serial.begin(NANIT_BAUD);
  delay(100);

  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL);

  if (strlen(STA_SSID) > 0) {
    WiFi.begin(STA_SSID, STA_PASSWORD);
  }

  server.begin();
  server.setNoDelay(true);

  uartBuf.reserve(200);
  blink(3);

  Serial.println("INFO,esp-bridge,1.0.0");
  Serial.print("WIFI,AP,");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  acceptClients();
  for (int i = 0; i < MAX_CLIENTS; ++i) pollClient(i);
  pollUart();
}
