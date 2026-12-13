// Controla os padrões de luz do LED que indicam o estado do ESP32.
#include <Arduino.h>

#include "status_led.hpp"
#include "../../include/config.hpp"

namespace zephora::status_led {

static LedMode s_mode = LedMode::CONNECTING;

void begin()
{
    if (config::kStatusLedPin < 0) {
        return;
    }
    pinMode(config::kStatusLedPin, OUTPUT);
    digitalWrite(config::kStatusLedPin, LOW);
}

void set(LedMode m)
{
    s_mode = m;
}

static bool level(uint32_t t)
{
    switch (s_mode) {
    case LedMode::PORTAL:     return (t % 300) < 150;
    case LedMode::CONNECTING: return (t % 2000) < 1000;
    case LedMode::ONLINE:     return (t % 5000) < 60;
    case LedMode::ATTENTION: {
        uint32_t p = t % 2000;
        return p < 100 || (p >= 250 && p < 350);
    }
    case LedMode::ERROR:      return (t % 1000) < 900;
    case LedMode::BUTTON:     return true;
    default:                  return false;
    }
}

void update(uint32_t now_ms)
{
    if (config::kStatusLedPin < 0) {
        return;
    }
    digitalWrite(config::kStatusLedPin, level(now_ms) ? HIGH : LOW);
}

}
