// Monta os dados de sincronização e interpreta comandos recebidos da API.
#include <ArduinoJson.h>

#include "sync_protocol.hpp"

namespace zephora {

std::string build_sync_payload(const ChannelRegistry &registry, const char* firmware)
{
    JsonDocument doc;
    if (firmware && *firmware) {
        doc["firmware"] = firmware;
    }
    JsonArray devices = doc["devices"].to<JsonArray>();
    for (size_t i = 0; i < registry.size(); ++i) {
        const Channel &ch = registry.at(i);
        const TypeInfo &info = type_info(ch.type());
        JsonObject d = devices.add<JsonObject>();
        d["channel"] = ch.id();
        d["type"] = info.wire_name;
        d["name"] = ch.name();
        ch.write_state(d["state"].to<JsonObject>());
    }
    std::string out;
    serializeJson(doc, out);
    return out;
}

static uint32_t clamp_poll(JsonVariantConst v)
{
    if (!v.is<uint32_t>()) {
        return kDefaultPollMs;
    }
    uint32_t ms = v.as<uint32_t>();
    if (ms < kMinPollMs) {
        return kMinPollMs;
    }
    if (ms > kMaxPollMs) {
        return kMaxPollMs;
    }
    return ms;
}

SyncResponse handle_sync_response(const char* body, size_t len, ChannelRegistry &registry)
{
    SyncResponse result;
    if (!body || len == 0) {
        return result;
    }

    JsonDocument filter;
    filter["pollIntervalMs"] = true;
    filter["commands"][0]["channel"] = true;
    filter["commands"][0]["state"] = true;
    filter["executions"][0]["channel"] = true;
    filter["executions"][0]["executionConfig"] = true;

    JsonDocument doc;
    if (deserializeJson(doc, body, len, DeserializationOption::Filter(filter))) {
        return result;
    }
    if (!doc.is<JsonObject>()) {
        return result;
    }

    result.valid = true;
    result.poll_interval_ms = clamp_poll(doc["pollIntervalMs"]);

    JsonArrayConst commands = doc["commands"].as<JsonArrayConst>();
    for (JsonVariantConst cmd : commands) {
        const char* channel_id = cmd["channel"].is<const char*>() ? cmd["channel"].as<const char*>() : nullptr;
        Channel* ch = registry.find(channel_id);
        JsonObjectConst state = cmd["state"].as<JsonObjectConst>();
        bool ok = false;
        if (ch && !state.isNull() && state.size() == 1) {
            const TypeInfo &info = type_info(ch->type());
            JsonVariantConst value = state[info.state_key];
            if (info.controllable && value.is<bool>()) {
                ok = ch->set_state(value.as<bool>());
            }
        }
        if (ok) {
            if (result.applied < 255) {
                ++result.applied;
            }
        } else    {
            if (result.rejected < 255) {
                ++result.rejected;
            }
        }
    }

    JsonArrayConst executions = doc["executions"].as<JsonArrayConst>();
    for (JsonVariantConst execution : executions) {
        const char* channel_id = execution["channel"].is<const char*>()
                                 ? execution["channel"].as<const char*>()
                                 : nullptr;
        Channel* ch = registry.find(channel_id);
        JsonObjectConst config = execution["executionConfig"].as<JsonObjectConst>();
        bool ok = ch && !config.isNull() &&
                  ch->set_execution_config(config);
        if (ok) {
            if (result.configs_applied < 255) {
                ++result.configs_applied;
            }
        } else    {
            if (result.configs_rejected < 255) {
                ++result.configs_rejected;
            }
        }
    }
    return result;
}

}
