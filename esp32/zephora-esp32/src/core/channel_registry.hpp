// Declara o registro que valida e organiza os canais do ESP32.
#pragma once
#include <stddef.h>

#include "channel.hpp"

namespace zephora {

constexpr size_t kMaxChannels = 32;
constexpr size_t kMaxChannelIdLen = 32;
constexpr size_t kMaxNameLen = 60;

enum class AddResult { OK, FULL, INVALID_ID, INVALID_NAME, DUPLICATE };

class ChannelRegistry {
public:
    AddResult add(Channel &ch);
    size_t size() const
    {
        return count;
    }
    Channel &at(size_t i)
    {
        return *items[i];
    }
    const Channel &at(size_t i) const
    {
        return *items[i];
    }
    Channel* find(const char* id);

    bool changed_since_report() const;
    void commit_reported();

    static bool is_valid_id(const char* id);

private:
    Channel* items[kMaxChannels] = {};
    bool reported_states[kMaxChannels] = {};
    bool has_report[kMaxChannels] = {};
    size_t count = 0;
};

}
