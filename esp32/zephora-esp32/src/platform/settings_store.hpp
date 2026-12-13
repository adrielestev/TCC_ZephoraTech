// Define as configurações do ESP32 e as operações para salvá-las.
#pragma once

#include <string>

namespace zephora {

struct Settings {
    std::string ssid;
    std::string wifi_password;
    std::string credential;
};

namespace settings {

bool load(Settings &s);
bool save_network(Settings &s, const std::string &ssid, const std::string &password);
bool save_channel_execution_config(const char* channel_id, const char* json);
bool load_channel_execution_config(const char* channel_id, std::string &json);

// Gere a credencial com o rádio Wi-Fi ligado para usar o TRNG do chip.
bool ensure_credential(Settings &s);

void request_portal();
bool take_portal_request();

void factory_reset();

}
}
