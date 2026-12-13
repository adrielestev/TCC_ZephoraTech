// Declara as operações de sincronização com a API e de classificação de falhas HTTP.
#pragma once
#include <stdint.h>

#include <string>

#include "../core/server_url.hpp"
#include "../core/sync_scheduler.hpp"

namespace zephora {

struct HttpResult {
    int status = 0;
    std::string body;
    uint32_t retry_after_ms = 0;
    std::string problem;
};

HttpResult post_sync(const ServerUrl &server, const std::string &credential, const std::string &payload);

FailureKind classify_failure(const HttpResult &r);

}
