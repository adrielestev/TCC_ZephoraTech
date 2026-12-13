// Define os estados que o LED usa para indicar a situação do ESP32.
#pragma once
#include <stdint.h>

namespace zephora {

enum class LedMode : uint8_t { OFF, PORTAL, CONNECTING, ONLINE, ATTENTION, ERROR, BUTTON };

namespace status_led {
void begin();
void set(LedMode mode);
void update(uint32_t now_ms);
}

}
