// Gerencia a conexão Wi-Fi e a disponibilidade do relógio para HTTPS.
#pragma once

#include <stdint.h>

#include "settings_store.hpp"

namespace zephora {
namespace network {

enum class WifiEvent {
    NONE,
    CONNECTED,
    DISCONNECTED
};

void prepare();
void begin(const Settings &settings);
WifiEvent maintain_wifi(uint32_t now, const Settings &settings);
bool connected();
bool clock_ready(bool required);
void maintain_clock(uint32_t now, bool required);

}
}
