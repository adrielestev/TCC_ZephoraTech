// Define o registro de mensagens do firmware pela porta serial.
#pragma once
#include <Arduino.h>
// Log na serial (115200). Nao passe senhas, credenciais, tokens ou headers de autenticacao.
#define ZLOG(fmt, ...) Serial.printf("[%7lu] " fmt "\n", static_cast<unsigned long>(millis()), ##__VA_ARGS__)
