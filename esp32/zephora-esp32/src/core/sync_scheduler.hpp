// Calcula quando sincronizar e como reagir a falhas de rede ou do servidor.
#pragma once

#include <stdint.h>

#include "sync_protocol.hpp"

namespace zephora {

enum class FailureKind {
    NETWORK,
    SERVER,
    AUTH,
    RATE_LIMIT,
    BAD_REQUEST,
};

class SyncScheduler {
public:
    bool due(uint32_t now) const
    {
        return elapsed(now, next_due_ms) >= 0;
    }

    void on_success(uint32_t now, uint32_t poll_ms, bool had_commands)
    {
        failure_count = 0;
        in_backoff = false;
        poll_interval_ms = poll_ms;
        last_attempt_ms = now;
        next_due_ms = now + (had_commands ? s_min_gap_ms : poll_ms);
    }

    void on_failure(uint32_t now, FailureKind kind, uint32_t retry_after_ms = 0)
    {
        if (failure_count < 31) {
            ++failure_count;
        }
        in_backoff = true;
        last_attempt_ms = now;
        next_due_ms = now + backoff_ms(kind, failure_count, retry_after_ms);
    }

    void on_local_change(uint32_t now)
    {
        if (in_backoff) {
            return;
        }
        uint32_t earliest = last_attempt_ms + s_min_gap_ms;
        uint32_t target = elapsed(now, earliest) >= 0 ? now : earliest;
        if (elapsed(target, next_due_ms) < 0) {
            next_due_ms = target;
        }
    }

    void reset(uint32_t now)
    {
        failure_count = 0;
        in_backoff = false;
        last_attempt_ms = now - s_min_gap_ms;
        next_due_ms = now;
    }

    uint8_t failures() const
    {
        return failure_count;
    }
    uint32_t next_due_time_ms() const
    {
        return next_due_ms;
    }

    static uint32_t backoff_ms(FailureKind kind, uint8_t failures, uint32_t retry_after_ms)
    {
        uint32_t base, cap;
        switch (kind) {
        case FailureKind::AUTH:       base = 15000; cap = 120000; break;
        case FailureKind::RATE_LIMIT: base = 30000; cap = 120000; break;
        case FailureKind::BAD_REQUEST: base = 30000; cap = 60000;  break;
        default:                      base = 2000;  cap = 60000;  break;
        }
        uint32_t delay = base;
        for (uint8_t i = 1; i < failures && delay < cap; ++i) {
            delay *= 2;
        }
        if (delay > cap) {
            delay = cap;
        }
        if (retry_after_ms > delay) {
            delay = retry_after_ms > 300000 ? 300000 : retry_after_ms;
        }
        return delay;
    }

private:
    static constexpr uint32_t s_min_gap_ms = 1000;

    static int32_t elapsed(uint32_t now, uint32_t ref)
    {
        return static_cast<int32_t>(now - ref);
    }

    uint32_t next_due_ms = 0, last_attempt_ms = 0, poll_interval_ms = kDefaultPollMs;
    uint8_t failure_count = 0;
    bool in_backoff = false;
};

}
