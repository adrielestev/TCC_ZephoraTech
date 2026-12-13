// Implementa o cadastro, a validação e a busca dos canais do ESP32.
#include <string.h>

#include "channel_registry.hpp"

namespace zephora {

bool ChannelRegistry::is_valid_id(const char* id)
{
    if (!id) {
        return false;
    }
    size_t n = strlen(id);
    if (n < 1 || n > kMaxChannelIdLen) {
        return false;
    }
    for (size_t i = 0; i < n; ++i) {
        char c = id[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                  c == '_' || c == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

AddResult ChannelRegistry::add(Channel &ch)
{
    if (count >= kMaxChannels) {
        return AddResult::FULL;
    }
    if (!is_valid_id(ch.id())) {
        return AddResult::INVALID_ID;
    }
    const char* name = ch.name();
    if (!name || strlen(name) < 1 || strlen(name) > kMaxNameLen) {
        return AddResult::INVALID_NAME;
    }
    if (find(ch.id())) {
        return AddResult::DUPLICATE;
    }
    items[count++] = &ch;
    return AddResult::OK;
}

Channel* ChannelRegistry::find(const char* id)
{
    if (!id) {
        return nullptr;
    }
    for (size_t i = 0; i < count; ++i)
        if (strcmp(items[i]->id(), id) == 0) {
            return items[i];
        }
    return nullptr;
}

bool ChannelRegistry::changed_since_report() const
{
    for (size_t i = 0; i < count; ++i)
        if (!has_report[i] || reported_states[i] != items[i]->state()) {
            return true;
        }
    return false;
}

void ChannelRegistry::commit_reported()
{
    for (size_t i = 0; i < count; ++i) {
        reported_states[i] = items[i]->state();
        has_report[i] = true;
    }
}

}
