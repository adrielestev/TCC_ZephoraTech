// Define os dados e as funções do protocolo de sincronização com a API.
#pragma once

#include <stddef.h>
#include <stdint.h>

#include <string>

#include "channel_registry.hpp"

namespace zephora {

constexpr uint32_t kDefaultPollMs = 3000;
constexpr uint32_t kMinPollMs = 1000;
constexpr uint32_t kMaxPollMs = 60000;

std::string build_sync_payload(const ChannelRegistry &registry, const char* firmware);

struct SyncResponse {
    bool valid = false;
    uint32_t poll_interval_ms = kDefaultPollMs;
    uint8_t applied = 0;
    uint8_t rejected = 0;
    uint8_t configs_applied = 0;
    uint8_t configs_rejected = 0;
};

SyncResponse handle_sync_response(const char* body, size_t len, ChannelRegistry &registry);

}
