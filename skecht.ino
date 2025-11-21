/* --------------------------------------------------------------------------
PROJETO: Smart Office Monitor - Global Solutions 2025
-------------------------------------------------------------------------- */

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// ------------------- HARDWARE ---------------------
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define POT_PIN 34
#define TRIGGER_PIN 5
#define ECHO_PIN 18
#define ALERT_LED_PIN 2
#define BUZZER_PIN 4

// ------------------- WIFI / CLOUD ---------------------
const char* ssid = "Wokwi-GUEST"; 
const char* password = ""; 

const char* apiKey = "3E0PG1JHGSVC6MHF"; 
const char* server = "http://api.thingspeak.com"; 

// ------------------- MULTITAREFA ---------------------
unsigned long lastTime = 0;
unsigned long timerDelay = 15000;

// ------------------- CONTROLE DE BEEP -----------------
unsigned long lastBeep = 0;
bool beepAtivo = false;

void beepCurto(int freq, int duracao, int intervalo) {
  unsigned long agora = millis();

  if (!beepAtivo && agora - lastBeep > intervalo) {
    tone(BUZZER_PIN, freq);
    beepAtivo = true;
    lastBeep = agora;
  }

  if (beepAtivo && agora - lastBeep > duracao) {
    noTone(BUZZER_PIN);
    beepAtivo = false;
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(POT_PIN, INPUT);
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(ALERT_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(ALERT_LED_PIN, LOW);
  noTone(BUZZER_PIN);

  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println(" conectado!");
}

void loop() {
  // ============================================================
  // COLETA DE DADOS
  // ============================================================

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) { h = 50; t = 25; }

  int potValue = analogRead(POT_PIN);
  int heartRate = map(potValue, 0, 4095, 40, 110); // CORRIGIDO

  long duracao, distancia;
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);
  duracao = pulseIn(ECHO_PIN, HIGH);
  distancia = (duracao / 2) * 0.0344;

  if (distancia <= 0) distancia = 100; // CORRIGIDO (não aciona à toa)

  // ============================================================
  // PROCESSAMENTO E ALERTAS (CORRIGIDO)
  // ============================================================

  if (heartRate > 85) {
    digitalWrite(ALERT_LED_PIN, HIGH);
    beepCurto(1000, 120, 400);   // freq, duração, intervalo
  }
  else if (distancia < 25) {
    digitalWrite(ALERT_LED_PIN, HIGH);
    beepCurto(600, 80, 600);
  }
  else if (t > 45 || h < 30) { // limites ajustados
    digitalWrite(ALERT_LED_PIN, HIGH);
    beepCurto(1400, 150, 700);
  }
  else {
    digitalWrite(ALERT_LED_PIN, LOW);
    noTone(BUZZER_PIN);
    beepAtivo = false;
  }

  // ============================================================
  // ENVIO CLOUD
  // ============================================================

  if ((millis() - lastTime) > timerDelay) {

    Serial.println("\n--- TELEMETRIA ---");
    Serial.printf("BPM: %d | Dist: %ld cm | Temp: %.1fC | Umid: %.1f%%\n",
                  heartRate, distancia, t, h);

    if (WiFi.status() == WL_CONNECTED) {

      HTTPClient http;

      String url = String(server) + "/update?api_key=" + apiKey + 
          "&field1=" + String(t) + 
          "&field2=" + String(h) + 
          "&field3=" + String(heartRate) + 
          "&field4=" + String(distancia);

      http.begin(url);
      int httpCode = http.GET();

      if (httpCode > 0) Serial.printf("Enviado! Code: %d\n", httpCode);
      else Serial.printf("Falha: %d\n", httpCode);

      http.end();
    }

    lastTime = millis();
  }

  delay(30);
}
