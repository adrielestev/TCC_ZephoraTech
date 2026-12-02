// Firmware principal do ESP32: configura aparelhos, conecta à rede e sincroniza estados e comandos com a API.
// Zephora — firmware padrão do módulo ESP32.
// Fluxo (igual ao fluxograma "Admin: cadastro de ESP32 e aparelhos"):
//   1) 1º boot: gera a credencial única e abre o portal "Zephora-XXXXXX" (Wi-Fi);
//   2) o admin cola a credencial no app (POST /api/esp32) e o módulo passa a sincronizar;
//   3) a 1ª sincronização (POST /api/device-sync) torna o módulo "online" e revela os aparelhos;
//   4) a cada ciclo: envia o estado dos aparelhos e executa os comandos recebidos.
#include <Arduino.h>
#include <ArduinoJson.h>

#include "../include/config.h"
#include "core/channel_registry.h"
#include "core/server_url.h"
#include "core/sync_protocol.h"
#include "core/sync_scheduler.h"
#include "hardware/hardware_setup.h"
#include "platform/config_portal.h"
#include "platform/log.h"
#include "platform/network_manager.h"
#include "platform/settings_store.h"
#include "platform/status_led.h"
#include "platform/sync_client.h"

using namespace zephora;

namespace {

Settings gSettings;
ChannelRegistry gRegistry;
SyncScheduler gScheduler;
ServerUrl gServer;

LedMode gSyncLed = LedMode::Connecting;
int gLastLoggedStatus = 0;

// Botão BOOT: solte entre 5 s e 15 s = portal; segure 15 s = restaurar de fábrica
bool gButtonDown = false;
uint32_t gButtonSinceMs = 0;

void doSync(uint32_t now) {
  std::string payload = buildSyncPayload(gRegistry, ZEPHORA_FIRMWARE_VERSION);
  HttpResult res = postSync(gServer, gSettings.credential, payload);

  if (res.status == 200) {
    gRegistry.commitReported();  // o servidor já tem o estado enviado (antes de aplicar comandos)
    SyncResponse sr = handleSyncResponse(res.body.data(), res.body.size(), gRegistry);
    if (sr.valid) {
      if (gLastLoggedStatus != 200) ZLOG("Sincronizado com o servidor");
      if (sr.applied || sr.rejected) ZLOG("Comandos: %u aplicados, %u ignorados", sr.applied, sr.rejected);
      if (sr.configsApplied || sr.configsRejected)
        ZLOG("Configuracoes: %u aplicadas, %u rejeitadas", sr.configsApplied, sr.configsRejected);
      gLastLoggedStatus = 200;
      gSyncLed = LedMode::Online;
      gScheduler.onSuccess(now, sr.pollIntervalMs, sr.applied > 0);
      return;
    }
    res.status = 502;  // 200 com corpo ilegível: trata como falha do servidor
  }

  FailureKind kind = classifyFailure(res);
  if (res.status != gLastLoggedStatus) {  // loga só quando o resultado muda (sem inundar a serial)
    if (res.status <= 0)
      ZLOG("Falha de comunicacao (HTTP %d): %s", res.status,
           res.problem.empty() ? "erro sem detalhe" : res.problem.c_str());
    else if (res.status == 401) ZLOG("Credencial não reconhecida: cadastre este módulo no app (Administração › Módulos ESP32)");
    else if (res.status == 404) ZLOG("Servidor respondeu 404: confira o endpoint da API configurado no firmware");
    else ZLOG("Servidor respondeu HTTP %d", res.status);
    gLastLoggedStatus = res.status;
  }
  gSyncLed = (kind == FailureKind::Auth) ? LedMode::Attention : LedMode::Error;
  gScheduler.onFailure(now, kind, res.retryAfterMs);
}

void handleButton(uint32_t now) {
  if (config::kButtonPin < 0) return;
  bool down = digitalRead(config::kButtonPin) == LOW;
  if (down && !gButtonDown) { gButtonDown = true; gButtonSinceMs = now; }
  if (down && gButtonDown && now - gButtonSinceMs >= config::kPortalHoldMs) status_led::set(LedMode::Button);
  if (!down && gButtonDown) {
    uint32_t held = now - gButtonSinceMs;
    gButtonDown = false;
    if (held >= config::kFactoryResetHoldMs) {
      ZLOG("Restaurando de fábrica");
      settings::factoryReset();
      delay(config::kRebootDelayMs);
      ESP.restart();
    } else if (held >= config::kPortalHoldMs) {
      ZLOG("Abrindo o portal de configuração");
      settings::requestPortal();
      delay(config::kRebootDelayMs);
      ESP.restart();
    }
  }
  // Segurou 15 s sem soltar: restaura sem esperar
  if (down && gButtonDown && now - gButtonSinceMs >= config::kFactoryResetHoldMs) {
    ZLOG("Restaurando de fábrica");
    settings::factoryReset();
    delay(config::kRebootDelayMs);
    ESP.restart();
  }
}

void fatalStorageFailure(const char* message) {
  ZLOG("%s; firmware parado", message);
  status_led::set(LedMode::Error);
  while (true) {
    status_led::update(millis());
    delay(100);
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  status_led::begin();
  if (config::kButtonPin >= 0) pinMode(config::kButtonPin, INPUT_PULLUP);

  // Aparelhos primeiro: relés começam desligados mesmo se o portal abrir
  hardwareSetup(gRegistry);
  for (size_t i = 0; i < gRegistry.size(); ++i) gRegistry.at(i).begin();

  if (!settings::load(gSettings))
    fatalStorageFailure("Falha ao carregar configuracoes da NVS");
  for (size_t i = 0; i < gRegistry.size(); ++i) {
    Channel& channel = gRegistry.at(i);
    if (channel.type() != DeviceType::PresenceSensor) continue;
    std::string executionJson;
    if (!settings::loadChannelExecutionConfig(channel.id(), executionJson)) continue;
    JsonDocument execution;
    if (deserializeJson(execution, executionJson) != DeserializationError::Ok ||
        !execution.is<JsonObjectConst>()) {
      ZLOG("Configuracao persistida invalida para o canal %s", channel.id());
      continue;
    }
    if (!channel.setExecutionConfig(execution.as<JsonObjectConst>(), false))
      ZLOG("Nao foi possivel aplicar configuracao persistida para o canal %s", channel.id());
  }
  network::prepare();  // rádio ligado => gerador de números aleatórios de verdade
  if (!settings::ensureCredential(gSettings))
    fatalStorageFailure("Falha ao persistir credencial do modulo");

  Serial.println();
  Serial.println("=== Zephora ESP32 ===");
  Serial.printf("Firmware %s | %u aparelho(s)\n", ZEPHORA_FIRMWARE_VERSION, static_cast<unsigned>(gRegistry.size()));

  bool serverOk = parseServerUrl(config::kDefaultServerUrl, gServer);
  bool configured = !gSettings.ssid.empty() && serverOk;
  bool forcePortal = settings::takePortalRequest();
  if (!configured || forcePortal) portal::run(gSettings, configured);  // não retorna

  status_led::set(LedMode::Connecting);
  network::begin(gSettings);
  gScheduler.reset(millis());
}

void loop() {
  uint32_t now = millis();

  handleButton(now);
  for (size_t i = 0; i < gRegistry.size(); ++i) gRegistry.at(i).update(now);
  if (network::maintainWifi(now, gSettings) == network::WifiEvent::Connected)
    gScheduler.reset(now);

  bool connected = network::connected();
  if (connected) network::maintainClock(now, gServer.https);

  if (gRegistry.changedSinceReport()) gScheduler.onLocalChange(now);

  bool clockReady = network::clockReady(gServer.https);
  if (connected && clockReady && gScheduler.due(now)) doSync(now);

  if (!gButtonDown || now - gButtonSinceMs < config::kPortalHoldMs)
    status_led::set(!connected || !clockReady ? LedMode::Connecting : gSyncLed);
  status_led::update(now);
  delay(2);
}
