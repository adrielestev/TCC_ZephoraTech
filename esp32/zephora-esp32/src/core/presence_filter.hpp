// Filtra leituras do sensor de presença para ignorar o aquecimento e atrasos sem movimento.
#pragma once
#include <stdint.h>

namespace zephora {

class PresenceFilter {
public:
    PresenceFilter(uint32_t hold_ms_arg, uint32_t warmup_ms_arg)
        : hold_ms(hold_ms_arg), warmup_ms(warmup_ms_arg) {}

    bool set_config(uint32_t hold_ms_arg, uint32_t warmup_ms_arg)
    {
        hold_ms = hold_ms_arg;
        warmup_ms = warmup_ms_arg;
        return true;
    }

    bool update(bool raw, uint32_t now_ms)
    {
        if (!is_started) {
            is_started = true;
            start_ms = now_ms;
        }
        if (now_ms - start_ms < warmup_ms) {
            return false;
        }
        if (raw) {
            is_present = true;
            last_raw_ms = now_ms;
        } else if (is_present && now_ms - last_raw_ms >= hold_ms) {
            is_present = false;
        }
        return is_present;
    }

    bool present() const
    {
        return is_present;
    }

private:
    uint32_t hold_ms;
    uint32_t warmup_ms;
    uint32_t start_ms = 0;
    uint32_t last_raw_ms = 0;
    bool is_started = false;
    bool is_present = false;
};

}
