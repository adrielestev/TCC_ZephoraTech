// Define a interface comum dos aparelhos conectados ao ESP32.
#pragma once
#include <stdint.h>

#include <ArduinoJson.h>

#include "device_catalog.hpp"

namespace zephora {

class Channel {
public:
    virtual ~Channel() = default;

    virtual const char* id() const = 0;
    virtual const char* name() const = 0;
    virtual DeviceType type() const = 0;

    virtual void begin() {}
    virtual void update(uint32_t) {}
    virtual bool state() const = 0;
    virtual void write_state(JsonObject state) const
    {
        state[type_info(type()).state_key] = this->state();
    }
    virtual bool set_state(bool)
    {
        return false;
    }
    virtual bool set_execution_config(JsonObjectConst, bool = true)
    {
        return false;
    }
};

}
