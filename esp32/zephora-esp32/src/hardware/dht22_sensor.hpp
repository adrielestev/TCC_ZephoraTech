// Lê a temperatura do sensor DHT22 e disponibiliza o valor como aparelho.
#pragma once
#include <Arduino.h>
#include <DHT.h>

#include "../core/channel.hpp"

namespace zephora {

class Dht22Sensor : public Channel {
public:
    Dht22Sensor(const char* id_arg, const char* name_arg, uint8_t pin_arg)
        : channel_id(id_arg), channel_name(name_arg), dht(pin_arg, DHT22) {}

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
        return DeviceType::TEMPERATURE_SENSOR;
    }

    void begin() override
    {
        dht.begin();
    }

    void update(uint32_t now_ms) override
    {
        if (now_ms - last_read_ms < s_read_interval_ms) {
            return;
        }
        last_read_ms = now_ms;
        const float reading = dht.readTemperature();
        if (!isnan(reading)) {
            temperature_c = reading;
        }
    }

    bool state() const override
    {
        return false;
    }
    void write_state(JsonObject state) const override
    {
        state["temperature"] = temperature_c;
    }

private:
    static constexpr uint32_t s_read_interval_ms = 2000;
    const char* channel_id;
    const char* channel_name;
    DHT dht;
    float temperature_c = 0.0F;
    uint32_t last_read_ms = 0;
};

}
