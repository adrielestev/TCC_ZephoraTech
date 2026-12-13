// Define os tipos de aparelho e os dados usados para representá-los no protocolo.
#pragma once

#include <stdint.h>

namespace zephora {

enum class DeviceType : uint8_t { LIGHT, PRESENCE_SENSOR, TEMPERATURE_SENSOR };

struct TypeInfo {
    DeviceType type;
    const char* wire_name;
    const char* state_key;
    bool controllable;
};

inline const TypeInfo &type_info(DeviceType t)
{
    static constexpr TypeInfo s_types[] = {
        {DeviceType::LIGHT, "light", "on", true},
        {DeviceType::PRESENCE_SENSOR, "presence_sensor", "presence", false},
        {DeviceType::TEMPERATURE_SENSOR, "temperature_sensor", "temperature", false},
    };
    return s_types[static_cast<uint8_t>(t)];
}

}
