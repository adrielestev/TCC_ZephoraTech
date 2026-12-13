// Lê o sensor PIR e filtra as mudanças de presença.
#pragma once
#include <Arduino.h>

#include "../core/channel.hpp"
#include "../core/presence_filter.hpp"
#include "../platform/settings_store.hpp"

namespace zephora {

class PirSensor : public Channel {
public:
    PirSensor(const char* id_arg, const char* name_arg, uint8_t pin_arg, uint32_t hold_ms_arg = 30000,
              uint32_t warmup_ms_arg = 45000, bool active_high_arg = true)
        : channel_id(id_arg), channel_name(name_arg), pin(pin_arg), active_high(active_high_arg),
          presence_filter(hold_ms_arg, warmup_ms_arg), hold_ms(hold_ms_arg), warmup_ms(warmup_ms_arg) {}

    const char* id() const override
    {
        return channel_id;
    }
    const char* name() const override
    {
        return channel_name;
    }
    DeviceType type() const override
    {
        return DeviceType::PRESENCE_SENSOR;
    }

    void begin() override
    {
        pinMode(pin, INPUT);
    }
    void update(uint32_t now_ms) override
    {
        bool raw = (digitalRead(pin) == HIGH) == active_high;
        is_present = presence_filter.update(raw, now_ms);
    }
    bool state() const override
    {
        return is_present;
    }
    bool set_execution_config(JsonObjectConst config, bool persist = true) override
    {
        if (config.size() != 2 ||
                !config["holdMs"].is<uint32_t>() ||
                !config["warmupMs"].is<uint32_t>()) {
            return false;
        }
        uint32_t new_hold_ms = config["holdMs"].as<uint32_t>();
        uint32_t new_warmup_ms = config["warmupMs"].as<uint32_t>();
        if (new_hold_ms > 3600000 || new_warmup_ms > 600000) {
            return false;
        }
        bool changed = hold_ms != new_hold_ms || warmup_ms != new_warmup_ms;
        if (changed && persist) {
            char json[64];
            snprintf(json, sizeof(json), "{\"holdMs\":%lu,\"warmupMs\":%lu}",
                     static_cast<unsigned long>(new_hold_ms),
                     static_cast<unsigned long>(new_warmup_ms));
            if (!settings::save_channel_execution_config(channel_id, json)) {
                return false;
            }
        }
        hold_ms = new_hold_ms;
        warmup_ms = new_warmup_ms;
        presence_filter.set_config(new_hold_ms, new_warmup_ms);
        return true;
    }

private:
    const char* channel_id;
    const char* channel_name;
    uint8_t pin;
    bool active_high;
    PresenceFilter presence_filter;
    uint32_t hold_ms = 30000;
    uint32_t warmup_ms = 45000;
    bool is_present = false;
};

}
