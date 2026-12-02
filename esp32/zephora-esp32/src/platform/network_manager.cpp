// Implementa a conexão Wi-Fi, as tentativas de reconexão e a sincronização NTP.
#include "network_manager.h"

#include <Arduino.h>
#include <WiFi.h>
#include <esp_sntp.h>
#include <time.h>

#include "../../include/config.h"
#include "log.h"

namespace zephora {
namespace network {
namespace {

bool gClockRequested = false;
bool gClockReadyLogged = false;
uint32_t gLastNtpRetryMs = 0;
uint32_t gLastWifiBeginMs = 0;
uint32_t gOfflineSinceMs = 0;
bool gWasConnected = false;

void beginWifi(const Settings& settings) {
  WiFi.begin(settings.ssid.c_str(),
             settings.wifiPassword.empty() ? nullptr : settings.wifiPassword.c_str());
  gLastWifiBeginMs = millis();
  ZLOG("Conectando ao Wi-Fi \"%s\"...", settings.ssid.c_str());
}

}  // namespace

void prepare() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
}

void begin(const Settings& settings) {
  beginWifi(settings);
}

WifiEvent maintainWifi(uint32_t now, const Settings& settings) {
  bool isConnected = WiFi.status() == WL_CONNECTED;
  WifiEvent event = WifiEvent::None;

  if (isConnected) {
    if (!gWasConnected) {
      ZLOG("Wi-Fi conectado, IP %s", WiFi.localIP().toString().c_str());
      gWasConnected = true;
      event = WifiEvent::Connected;
    }
    gOfflineSinceMs = 0;
    return event;
  }

  if (gWasConnected) {
    ZLOG("Wi-Fi caiu");
    gWasConnected = false;
    event = WifiEvent::Disconnected;
  }
  if (gOfflineSinceMs == 0) gOfflineSinceMs = now ? now : 1;
  if (now - gOfflineSinceMs > config::kWifiRestartAfterOfflineMs) {
    ZLOG("Sem Wi-Fi há muito tempo: reiniciando");
    ESP.restart();
  }
  if (now - gLastWifiBeginMs > config::kWifiConnectTimeoutMs) beginWifi(settings);
  return event;
}

bool connected() {
  return WiFi.status() == WL_CONNECTED;
}

bool clockReady(bool required) {
  return !required || time(nullptr) >= config::kMinValidEpoch;
}

void maintainClock(uint32_t now, bool required) {
  if (!required) return;
  if (clockReady(true)) {
    if (!gClockReadyLogged) ZLOG("Relogio sincronizado via NTP");
    gClockReadyLogged = true;
    return;
  }

  gClockReadyLogged = false;
  if (!gClockRequested) {
    configTime(0, 0, "pool.ntp.org", "time.google.com");
    gClockRequested = true;
    gLastNtpRetryMs = now;
    ZLOG("Solicitando horario via NTP");
  } else if (now - gLastNtpRetryMs >= config::kNtpRetryMs) {
    if (!esp_sntp_restart()) configTime(0, 0, "pool.ntp.org", "time.google.com");
    gLastNtpRetryMs = now;
    ZLOG("Horario NTP ainda indisponivel; tentando novamente (verifique DNS e UDP 123)");
  }
}

}  // namespace network
}  // namespace zephora
