// PC Remote - Etapa 3: ESP32 envia Magic Packet (Wake-on-LAN)
// Placa: ESP32 Dev Module (ESP32 D32, 30 pinos)
// Disparo: digite 'w' no Monitor Serial (115200) ou segure o botão BOOT por 1 s.

#include <WiFi.h>
#include <WiFiUdp.h>
#include "config.h"

WiFiUDP udp;
const int PINO_BOTAO = 0;            // botão BOOT
const unsigned long PRESSAO_MS = 1000;
const unsigned long PAUSA_MS = 5000; // evita disparos repetidos

unsigned long ultimoEnvio = 0;
unsigned long inicioPressao = 0;

bool conectarWiFi() {
  if (WiFi.status() == WL_CONNECTED) return true;
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_SENHA);
  Serial.print("Conectando ao Wi-Fi");
  unsigned long ini = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - ini < 15000) {
    delay(500);
    Serial.print(".");
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("\nConectado. IP: ");
    Serial.println(WiFi.localIP());
    return true;
  }
  Serial.println("\nFalha ao conectar.");
  return false;
}

void enviarMagicPacket() {
  if (millis() - ultimoEnvio < PAUSA_MS && ultimoEnvio != 0) {
    Serial.println("Aguarde alguns segundos antes de enviar de novo.");
    return;
  }
  if (!conectarWiFi()) return;

  // 6 bytes 0xFF + 16 repetições do MAC = 102 bytes
  uint8_t pacote[102];
  memset(pacote, 0xFF, 6);
  for (int i = 0; i < 16; i++) memcpy(&pacote[6 + i * 6], PC_MAC, 6);

  // Broadcast da rede local (ex.: 192.168.0.255)
  uint32_t ip = (uint32_t)WiFi.localIP();
  uint32_t mascara = (uint32_t)WiFi.subnetMask();
  IPAddress broadcast(ip | ~mascara);

  udp.beginPacket(broadcast, 9);
  udp.write(pacote, sizeof(pacote));
  bool ok = udp.endPacket();
  ultimoEnvio = millis();

  Serial.println(ok ? "Magic Packet enviado (comando enviado, sem confirmação de que o PC ligou)."
                    : "Falha ao enviar o pacote.");
}

void setup() {
  Serial.begin(115200);
  pinMode(PINO_BOTAO, INPUT_PULLUP);
  delay(500);
  Serial.println("PC Remote - teste de Wake-on-LAN");
  conectarWiFi();
}

void loop() {
  conectarWiFi();

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'w' || c == 'W') enviarMagicPacket();
  }

  // Botão BOOT: segurar 1 s para enviar
  if (digitalRead(PINO_BOTAO) == LOW) {
    if (inicioPressao == 0) inicioPressao = millis();
    if (millis() - inicioPressao >= PRESSAO_MS) {
      enviarMagicPacket();
      inicioPressao = 0;
      while (digitalRead(PINO_BOTAO) == LOW) delay(10);
    }
  } else {
    inicioPressao = 0;
  }
  delay(10);
}
