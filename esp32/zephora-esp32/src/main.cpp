// Firmware principal do ESP32: configura aparelhos, conecta à rede e sincroniza estados e comandos com a API.

#include <string>

#include <Arduino.h>
#include <ArduinoJson.h>

#include "../include/config.hpp"
#include "core/channel_registry.hpp"
#include "core/server_url.hpp"
#include "core/sync_protocol.hpp"
#include "core/sync_scheduler.hpp"
#include "hardware/hardware_setup.hpp"
#include "platform/config_portal.hpp"
#include "platform/log.hpp"
#include "platform/network_manager.hpp"
#include "platform/settings_store.hpp"
#include "platform/status_led.hpp"
#include "platform/sync_client.hpp"

using namespace zephora;

namespace {

Settings s_settings;
ChannelRegistry s_registry;
SyncScheduler s_scheduler;
ServerUrl s_server;

LedMode s_sync_led = LedMode::CONNECTING;
int s_last_logged_status = 0;

bool s_button_down = false;
uint32_t s_button_since_ms = 0;

void do_sync(uint32_t now)
{
    std::string payload = build_sync_payload(s_registry, ZEPHORA_FIRMWARE_VERSION);
    HttpResult res = post_sync(s_server, s_settings.credential, payload);

    if (res.status == 200) {
        s_registry.commit_reported();
        SyncResponse sr = handle_sync_response(res.body.data(), res.body.size(), s_registry);
        if (sr.valid) {
            if (s_last_logged_status != 200) {
                ZLOG("Sincronizado com o servidor");
            }
            if (sr.applied || sr.rejected) {
                ZLOG("Comandos: %u aplicados, %u ignorados", sr.applied, sr.rejected);
            }
            if (sr.configs_applied || sr.configs_rejected) {
                ZLOG("Configuracoes: %u aplicadas, %u rejeitadas", sr.configs_applied, sr.configs_rejected);
            }
            s_last_logged_status = 200;
            s_sync_led = LedMode::ONLINE;
            s_scheduler.on_success(now, sr.poll_interval_ms, sr.applied > 0);
            return;
        }
        res.status = 502;
    }

    FailureKind kind = classify_failure(res);
    if (res.status != s_last_logged_status) {
        if (res.status <= 0)
            ZLOG("Falha de comunicacao (HTTP %d): %s", res.status,
                 res.problem.empty() ? "erro sem detalhe" : res.problem.c_str());
        else if (res.status == 401) {
            ZLOG("Credencial não reconhecida: cadastre este módulo no app (Administração › Módulos ESP32)");
        } else if (res.status == 404) {
            ZLOG("Servidor respondeu 404: confira o endpoint da API configurado no firmware");
        } else {
            ZLOG("Servidor respondeu HTTP %d", res.status);
        }
        s_last_logged_status = res.status;
    }
    s_sync_led = (kind == FailureKind::AUTH) ? LedMode::ATTENTION : LedMode::ERROR;
    s_scheduler.on_failure(now, kind, res.retry_after_ms);
}

void handle_button(uint32_t now)
{
    if (config::kButtonPin < 0) {
        return;
    }
    bool down = digitalRead(config::kButtonPin) == LOW;
    if (down && !s_button_down) {
        s_button_down = true;
        s_button_since_ms = now;
    }
    if (down && s_button_down && now - s_button_since_ms >= config::kPortalHoldMs) {
        status_led::set(LedMode::BUTTON);
    }
    if (!down && s_button_down) {
        uint32_t held = now - s_button_since_ms;
        s_button_down = false;
        if (held >= config::kFactoryResetHoldMs) {
            ZLOG("Restaurando de fábrica");
            settings::factory_reset();
            delay(config::kRebootDelayMs);
            ESP.restart();
        } else if (held >= config::kPortalHoldMs) {
            ZLOG("Abrindo o portal de configuração");
            settings::request_portal();
            delay(config::kRebootDelayMs);
            ESP.restart();
        }
    }

    if (down && s_button_down && now - s_button_since_ms >= config::kFactoryResetHoldMs) {
        ZLOG("Restaurando de fábrica");
        settings::factory_reset();
        delay(config::kRebootDelayMs);
        ESP.restart();
    }
}

void fatal_storage_failure(const char* message)
{
    ZLOG("%s; firmware parado", message);
    status_led::set(LedMode::ERROR);
    while (true) {
        status_led::update(millis());
        delay(100);
    }
}

}

void setup()
{
    Serial.begin(115200);
    delay(200);
    status_led::begin();
    if (config::kButtonPin >= 0) {
        pinMode(config::kButtonPin, INPUT_PULLUP);
    }

    // Inicializa os relés antes de abrir o portal de configuração.
    hardware_setup(s_registry);
    for (size_t i = 0; i < s_registry.size(); ++i) {
        s_registry.at(i).begin();
    }

    if (!settings::load(s_settings)) {
        fatal_storage_failure("Falha ao carregar configuracoes da NVS");
    }
    for (size_t i = 0; i < s_registry.size(); ++i) {
        Channel &channel = s_registry.at(i);
        if (channel.type() != DeviceType::PRESENCE_SENSOR) {
            continue;
        }
        std::string execution_json;
        if (!settings::load_channel_execution_config(channel.id(), execution_json)) {
            continue;
        }
        JsonDocument execution;
        if (deserializeJson(execution, execution_json) != DeserializationError::Ok ||
                !execution.is<JsonObjectConst>()) {
            ZLOG("Configuracao persistida invalida para o canal %s", channel.id());
            continue;
        }
        if (!channel.set_execution_config(execution.as<JsonObjectConst>(), false)) {
            ZLOG("Nao foi possivel aplicar configuracao persistida para o canal %s", channel.id());
        }
    }
    network::prepare();
    if (!settings::ensure_credential(s_settings)) {
        fatal_storage_failure("Falha ao persistir credencial do modulo");
    }

    Serial.println();
    Serial.println("=== Zephora ESP32 ===");
    Serial.printf("Firmware %s | %u aparelho(s)\n", ZEPHORA_FIRMWARE_VERSION, static_cast<unsigned>(s_registry.size()));

    bool server_ok = parse_server_url(config::kDefaultServerUrl, s_server);
    bool configured = !s_settings.ssid.empty() && server_ok;
    bool force_portal = settings::take_portal_request();
    if (!configured || force_portal) {
        portal::run(s_settings, configured);
    }

    status_led::set(LedMode::CONNECTING);
    network::begin(s_settings);
    s_scheduler.reset(millis());
}

void loop()
{
    uint32_t now = millis();

    handle_button(now);
    for (size_t i = 0; i < s_registry.size(); ++i) {
        s_registry.at(i).update(now);
    }
    if (network::maintain_wifi(now, s_settings) == network::WifiEvent::CONNECTED) {
        s_scheduler.reset(now);
    }

    bool connected = network::connected();
    if (connected) {
        network::maintain_clock(now, s_server.https);
    }

    if (s_registry.changed_since_report()) {
        s_scheduler.on_local_change(now);
    }

    bool clock_ready = network::clock_ready(s_server.https);
    if (connected && clock_ready && s_scheduler.due(now)) {
        do_sync(now);
    }

    if (!s_button_down || now - s_button_since_ms < config::kPortalHoldMs) {
        status_led::set(!connected || !clock_ready ? LedMode::CONNECTING : s_sync_led);
    }
    status_led::update(now);
    delay(2);
}
