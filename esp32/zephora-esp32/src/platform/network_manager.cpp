// Implementa a conexão Wi-Fi, as tentativas de reconexão e a sincronização NTP.
#include <time.h>

#include <Arduino.h>
#include <WiFi.h>
#include <esp_sntp.h>

#include "network_manager.hpp"
#include "../../include/config.hpp"
#include "log.hpp"

namespace zephora {
namespace network {
namespace {

bool s_clock_requested = false;
bool s_clock_ready_logged = false;
uint32_t s_last_ntp_retry_ms = 0;
uint32_t s_last_wifi_begin_ms = 0;
uint32_t s_offline_since_ms = 0;
bool s_was_connected = false;

void begin_wifi(const Settings &settings)
{
    WiFi.begin(settings.ssid.c_str(),
               settings.wifi_password.empty() ? nullptr : settings.wifi_password.c_str());
    s_last_wifi_begin_ms = millis();
    ZLOG("Conectando ao Wi-Fi \"%s\"...", settings.ssid.c_str());
}

}

void prepare()
{
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
}

void begin(const Settings &settings)
{
    begin_wifi(settings);
}

WifiEvent maintain_wifi(uint32_t now, const Settings &settings)
{
    bool is_connected = WiFi.status() == WL_CONNECTED;
    WifiEvent event = WifiEvent::NONE;

    if (is_connected) {
        if (!s_was_connected) {
            ZLOG("Wi-Fi conectado, IP %s", WiFi.localIP().toString().c_str());
            s_was_connected = true;
            event = WifiEvent::CONNECTED;
        }
        s_offline_since_ms = 0;
        return event;
    }

    if (s_was_connected) {
        ZLOG("Wi-Fi caiu");
        s_was_connected = false;
        event = WifiEvent::DISCONNECTED;
    }
    if (s_offline_since_ms == 0) {
        s_offline_since_ms = now ? now : 1;
    }
    if (now - s_offline_since_ms > config::kWifiRestartAfterOfflineMs) {
        ZLOG("Sem Wi-Fi há muito tempo: reiniciando");
        ESP.restart();
    }
    if (now - s_last_wifi_begin_ms > config::kWifiConnectTimeoutMs) {
        begin_wifi(settings);
    }
    return event;
}

bool connected()
{
    return WiFi.status() == WL_CONNECTED;
}

bool clock_ready(bool required)
{
    return !required || time(nullptr) >= config::kMinValidEpoch;
}

void maintain_clock(uint32_t now, bool required)
{
    if (!required) {
        return;
    }
    if (clock_ready(true)) {
        if (!s_clock_ready_logged) {
            ZLOG("Relogio sincronizado via NTP");
        }
        s_clock_ready_logged = true;
        return;
    }

    s_clock_ready_logged = false;
    if (!s_clock_requested) {
        configTime(0, 0, "pool.ntp.org", "time.google.com");
        s_clock_requested = true;
        s_last_ntp_retry_ms = now;
        ZLOG("Solicitando horario via NTP");
    } else if (now - s_last_ntp_retry_ms >= config::kNtpRetryMs) {
        if (!esp_sntp_restart()) {
            configTime(0, 0, "pool.ntp.org", "time.google.com");
        }
        s_last_ntp_retry_ms = now;
        ZLOG("Horario NTP ainda indisponivel; tentando novamente (verifique DNS e UDP 123)");
    }
}

}
}
