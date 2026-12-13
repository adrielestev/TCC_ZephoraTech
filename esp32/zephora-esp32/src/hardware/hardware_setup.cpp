// Registra os aparelhos e sensores ligados a esta instalação do ESP32.
// ============================================================================
//  ÚNICO ARQUIVO A EDITAR EM CADA INSTALAÇÃO
//  Descreva aqui o que está ligado a ESTE ESP32. Todo o resto do firmware
//  (credencial, portal de configuração, Wi-Fi, sincronização com a API) é padrão.
//
//  Cada aparelho é um "canal" com:
//    id   -> identificador fixo no módulo (letras, números, _ e -, até 32). NÃO mude depois de
//            cadastrado no app: o servidor reconhece o aparelho por ele.
//    nome -> como aparece para o admin ao escolher os aparelhos (pode ser trocado no app).
//
//  Tipos disponíveis:  RelayLight (luz por relé)  ·  PirSensor (sensor de presença)
//  Pinos seguros no ESP32 DevKit: 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 32, 33
//  (evite 0, 2, 5, 12, 15 — usados na inicialização —, 6–11 — flash — e 34–39 para saída).
// ============================================================================
#include <Arduino.h>

#include "hardware_setup.hpp"

#include "../platform/log.hpp"
#include "dht22_sensor.hpp"
#include "pir_sensor.hpp"
#include "relay_light.hpp"

namespace zephora {

// ---- Aparelhos desta instalação ----
static PirSensor s_presenca("pir_1", "Presença da sala", /*pino*/ 27, /*segura presença por*/ 30000,
                            /*aquecimento*/ 45000);
static Dht22Sensor s_temperatura("temperature_1", "Temperatura da sala", /*pino*/ 26);
static RelayLight s_rele_1("relay_1", "Relé 1", /*pino*/ 18, /*ativo em nível baixo*/ true);
static RelayLight s_rele_2("relay_2", "Relé 2", /*pino*/ 19, /*ativo em nível baixo*/ true);
static RelayLight s_rele_3("relay_3", "Relé 3", /*pino*/ 21, /*ativo em nível baixo*/ true);
static RelayLight s_rele_4("relay_4", "Relé 4", /*pino*/ 22, /*ativo em nível baixo*/ true);

static void add(ChannelRegistry &registry, Channel &channel)
{
    AddResult r = registry.add(channel);
    if (r != AddResult::OK) {
        ZLOG("ERRO em hardware_setup: canal \"%s\" recusado (%s)", channel.id(),
             r == AddResult::DUPLICATE ? "id repetido"
             : r == AddResult::INVALID_ID ? "id inválido"
             : r == AddResult::INVALID_NAME ? "nome inválido" : "limite de 32 canais");
    }
}

void hardware_setup(ChannelRegistry &registry)
{
    add(registry, s_presenca);
    add(registry, s_temperatura);
    add(registry, s_rele_1);
    add(registry, s_rele_2);
    add(registry, s_rele_3);
    add(registry, s_rele_4);
}

}  // namespace zephora
