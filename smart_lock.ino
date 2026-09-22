#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>

// --- Configuración de la red WiFi que crea el D1 Mini ---
const char* ssid = "SmartLock_Puertas";
const char* password = "12345678"; // mínimo 8 caracteres

ESP8266WebServer server(80);

// --- Pines de control (seguros en el D1 Mini) ---
#define PIN_PUERTA1 D1
#define PIN_PUERTA2 D2
#define TIEMPO_APERTURA 3000 // milisegundos que la cerradura permanece activa

void setup() {
  Serial.begin(115200);

  pinMode(PIN_PUERTA1, OUTPUT);
  pinMode(PIN_PUERTA2, OUTPUT);
  digitalWrite(PIN_PUERTA1, LOW);
  digitalWrite(PIN_PUERTA2, LOW);

  // Inicia el sistema de archivos donde viven index.html, style.css y script.js
  if (!LittleFS.begin()) {
    Serial.println("Error al iniciar LittleFS");
    return;
  }

  // Crea la red WiFi propia (modo Access Point)
  WiFi.softAP(ssid, password);
  Serial.print("Red creada. IP: ");
  Serial.println(WiFi.softAPIP()); // normalmente 192.168.4.1

  // --- Rutas del servidor ---

  // Sirve los archivos estáticos (HTML, CSS, JS)
  server.serveStatic("/", LittleFS, "/index.html");
  server.serveStatic("/style.css", LittleFS, "/style.css");
  server.serveStatic("/script.js", LittleFS, "/script.js");

  // Rutas que abren cada puerta
  server.on("/abrir1", []() {
    digitalWrite(PIN_PUERTA1, HIGH);
    delay(TIEMPO_APERTURA);
    digitalWrite(PIN_PUERTA1, LOW);
    server.send(200, "text/plain", "Puerta 1 abierta");
  });

  server.on("/abrir2", []() {
    digitalWrite(PIN_PUERTA2, HIGH);
    delay(TIEMPO_APERTURA);
    digitalWrite(PIN_PUERTA2, LOW);
    server.send(200, "text/plain", "Puerta 2 abierta");
  });

  server.begin();
  Serial.println("Servidor iniciado");
}

void loop() {
  server.handleClient();
}
