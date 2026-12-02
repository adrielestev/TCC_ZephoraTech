// Gerencia a conexão Wi-Fi e a disponibilidade do relógio para HTTPS.
#pragma once

#include <stdint.h>

#include "settings_store.h"

namespace zephora {
namespace network {

enum class WifiEvent {
  None,
  Connected,
  Disconnected
};

void prepare();
void begin(const Settings& settings);
WifiEvent maintainWifi(uint32_t now, const Settings& settings);
bool connected();
bool clockReady(bool required);
void maintainClock(uint32_t now, bool required);

}  // namespace network
}  // namespace zephora
