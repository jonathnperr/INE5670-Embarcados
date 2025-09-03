#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <DHT.h>

// ========== CONFIGURAÇÕES DE HARDWARE ==========
#define DHTPIN 13                  // Pino do DHT11
#define DHTTYPE DHT11              // Tipo do sensor
#define UMIDADE_SOLO_PIN A0        // Pino do sensor de umidade do solo
#define LED_VERMELHO_PIN 12        // Pino LED vermelho
#define LED_VERDE_PIN 14           // Pino LED verde
#define UMIDADE_MINIMA 20          // Limite mínimo de umidade

// ========== CONFIGURAÇÕES DE REDE ==========
const char* ssid = "iPhone";        // SSID Wi-Fi
const char* password = "testeteste";        // Senha Wi-Fi

// ========== CONFIGURAÇÕES THINGSPEAK ==========
const char* thingSpeakApiKey = "MVT2GH75U245E30G";
const char* thingSpeakServer = "http://api.thingspeak.com/update";

// ========== VARIÁVEIS GLOBAIS ==========
float temperatura = 0.0;
float umidade = 0.0;
float umidadeSoloPercent = 0.0;
DHT dht(DHTPIN, DHTTYPE);  // Objeto DHT

void setup() {
  Serial.begin(115200);
  setupWiFi();
  setupSensors();
}

void setupWiFi() {
  Serial.print("Conectando ao Wi-Fi");
  WiFi.begin(ssid, password);
  
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
    delay(500);
    Serial.print(".");
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConectado! IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nFalha ao conectar no Wi-Fi!");
  }
}

void setupSensors() {
  Serial.println("Iniciando DHT11...");
  dht.begin();
  
  pinMode(LED_VERMELHO_PIN, OUTPUT);
  pinMode(LED_VERDE_PIN, OUTPUT);
  digitalWrite(LED_VERMELHO_PIN, LOW);
  digitalWrite(LED_VERDE_PIN, LOW);
}


void loop() {
  lerSensores();
  controlarLED();
  enviarParaBackend(temperatura, umidade, umidadeSoloPercent);
  //enviarParaThingSpeak(temperatura, umidade, umidadeSoloPercent);
  delay(15000); // Intervalo entre leituras
}

void lerSensores() {
  lerDHT11();
  lerUmidadeSolo();
}

void lerDHT11() {
  temperatura = dht.readTemperature();
  umidade = dht.readHumidity();

  if (isnan(temperatura) || isnan(umidade)) {
    Serial.println("Erro na leitura do DHT11");
    return;
  }

  Serial.println("--- Dados DHT11 ---");
  Serial.printf("Temperatura: %.2f °C\n", temperatura);
  Serial.printf("Umidade: %.2f %%\n", umidade);
}

void lerUmidadeSolo() {
  int valorSolo = analogRead(UMIDADE_SOLO_PIN);      
  umidadeSoloPercent = map(valorSolo, 1023, 0, 0, 100);

  Serial.printf("Umidade do solo: %.2f %%\n", umidadeSoloPercent);
}

void controlarLED() {
  if (umidadeSoloPercent >= UMIDADE_MINIMA) {
    digitalWrite(LED_VERDE_PIN, HIGH);
    digitalWrite(LED_VERMELHO_PIN, LOW);
    Serial.println("Umidade do solo OK - LED Verde");
  } else {
    digitalWrite(LED_VERDE_PIN, LOW);
    digitalWrite(LED_VERMELHO_PIN, HIGH);
    Serial.println("Umidade do solo BAIXA - LED Vermelho");
  }
}

void enviarParaBackend(float temp, float umid, float umidadeSoloPercent) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;
    
    String server = "http://172.20.10.2:3000/api/sensores";

    http.begin(client, server);
    http.addHeader("Content-Type", "application/json"); //tipo da req

    String payload = "{\"temperatura\":" + String(temperatura) +
                    ",\"umidade\":" + String(umidade) +
                    ",\"umidadeSolo\":" + String(umidadeSoloPercent) + "}";

    int httpResponseCode = http.POST(payload);

    if (httpResponseCode > 0) {
      Serial.print("Dados enviados: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Erro no envio: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("Wi-Fi desconectado. Não foi possível enviar.");
  }
}

/*void enviarParaThingSpeak(float temp, float umid, float umidadeSoloPercent) {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    String url = String(thingSpeakServer) +
                 "?api_key=" + thingSpeakApiKey +
                 "&field1=" + String(temp) +
                 "&field2=" + String(umid) +
                 "&field3=" + String(umidadeSoloPercent);

    http.begin(client, url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.print("Enviado com sucesso! Resposta: ");
      Serial.println(http.getString());
    } else {
      Serial.print("Erro ao enviar: ");
      Serial.println(httpCode);
    }

    http.end();
  } else {
    Serial.println("Wi-Fi desconectado. Não foi possível enviar.");
  }
}*/
