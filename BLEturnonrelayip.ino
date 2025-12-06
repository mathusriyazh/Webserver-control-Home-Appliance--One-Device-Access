#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "";
const char* password = "";

WebServer server(80);
#define RELAY_PIN 19

bool relayState = false;
String currentControllerIP = "";

// Dynamic HTML page function
String getHTML() {
  String html = "<!DOCTYPE html><html><head><title>Relay Control</title>"
                "<style>body{font-family:Arial;text-align:center;margin-top:50px;}"
                ".btn{padding:15px 30px;font-size:20px;margin:10px;border:none;color:white;cursor:pointer;}</style>"
                "</head><body>"
                "<h2>ESP32 Relay Control</h2>";

  if (relayState)
    html += "<button class='btn' style='background:green;' onclick=\"location.href='/off'\">ON (Click to OFF)</button>";
  else
    html += "<button class='btn' style='background:red;' onclick=\"location.href='/on'\">OFF (Click to ON)</button>";

  html += "<p>Controller IP: " + currentControllerIP + "</p>";
  html += "</body></html>";

  return html;
}

void handleRoot() {
  server.send(200, "text/html", getHTML());
}

// Relay ON
void relayOn() {
  String clientIP = server.client().remoteIP().toString();

  if (currentControllerIP == "" || currentControllerIP == clientIP) {
    currentControllerIP = clientIP;
    relayState = true;
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Relay ON by: " + currentControllerIP);
    server.send(200, "text/html", getHTML());
  } 
  else {
    server.send(403, "text/plain", "Access Denied! Relay is being controlled by another device.");
  }
}

// Relay OFF
void relayOff() {
  String clientIP = server.client().remoteIP().toString();

  if (currentControllerIP == clientIP) {
    relayState = false;
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Relay OFF by: " + currentControllerIP);

    // Release control so others can use
    currentControllerIP = "";  

    server.send(200, "text/html", getHTML());
}
  else {
    server.send(403, "text/plain", "Access Denied! Relay is being controlled by another device.");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  WiFi.begin(ssid, password);
  Serial.println("\nConnecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", relayOn);
  server.on("/off", relayOff);

  server.begin();
  Serial.println("Server started");
}

void loop() {
  server.handleClient();
}
