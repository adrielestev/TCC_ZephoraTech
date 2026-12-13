// Controla uma luz conectada a um módulo relé.
#pragma once
#include <Arduino.h>

#include "../core/channel.hpp"

namespace zephora {

class RelayLight : public Channel {
public:
    RelayLight(const char* id_arg, const char* name_arg, uint8_t pin_arg, bool active_low_arg = true)
        : channel_id(id_arg), channel_name(name_arg), pin(pin_arg), active_low(active_low_arg) {}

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
        return DeviceType::LIGHT;
    }

    void begin() override
    {
        // Define o nível antes de configurar o pino como saída para evitar pulso no relé.
        digitalWrite(pin, off_level());
        pinMode(pin, OUTPUT);
        is_on = false;
    }
    bool state() const override
    {
        return is_on;
    }
    bool set_state(bool value) override
    {
        is_on = value;
        digitalWrite(pin, value ? on_level() : off_level());
        return true;
    }

private:
    uint8_t on_level() const
    {
        return active_low ? LOW : HIGH;
    }
    uint8_t off_level() const
    {
        return active_low ? HIGH : LOW;
    }
    const char* channel_id;
    const char* channel_name;
    uint8_t pin;
    bool active_low;
    bool is_on = false;
};

}
