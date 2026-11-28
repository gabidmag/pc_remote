#pragma once
#include <stdint.h>

// Não publique este arquivo em repositório público.
#define WIFI_SSID  "NOME_DA_REDE"
#define WIFI_SENHA "SENHA_DA_REDE"

// Escolha qual MAC usar:
//   0 = teste agora (MAC do Wi-Fi do seu notebook)
//   1 = PC do seu irmão (MAC da placa Ethernet, com cabo de rede)
#define USAR_ETHERNET 0

// ipconfig /all -> "Endereço Físico".  AA-BB-CC-DD-EE-FF -> 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF
const uint8_t MAC_WIFI[6]     = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
const uint8_t MAC_ETHERNET[6] = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66};

#if USAR_ETHERNET
  #define PC_MAC MAC_ETHERNET
#else
  #define PC_MAC MAC_WIFI
#endif
