// Envia dados de sincronização à API por HTTP ou HTTPS.
#include <stdlib.h>
#include <string.h>

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>

#include "sync_client.hpp"
#include "../../include/config.hpp"
#include "../../include/server_ca.hpp"
#include "log.hpp"

namespace zephora {

static WiFiClient s_plain_client;
static WiFiClientSecure s_secure_client;
static HTTPClient s_http;

static bool configure_tls()
{
    if (strstr(kServerCaPem, "BEGIN CERTIFICATE")) {
        s_secure_client.setCACert(kServerCaPem);
        return true;
    }
    ZLOG("HTTPS sem certificado raiz: preencha include/server_ca.hpp (ou use http:// na rede interna).");
    return false;
}

HttpResult post_sync(const ServerUrl &server, const std::string &credential, const std::string &payload)
{
    HttpResult r;
    if (server.https && !configure_tls()) {
        r.status = -100;
        r.problem = "sem certificado raiz para HTTPS";
        return r;
    }

    const std::string url = server.sync_url(config::kSyncPath);
    bool started = server.https
                   ? s_http.begin(s_secure_client, url.c_str())
                   : s_http.begin(s_plain_client, url.c_str());
    if (!started) {
        r.status = -101;
        r.problem = "URL recusada pelo cliente HTTP";
        return r;
    }

    static const char* s_header_keys[] = {"Retry-After"};
    s_http.collectHeaders(s_header_keys, 1);
    s_http.setReuse(true);
    s_http.setConnectTimeout(config::kHttpTimeoutMs);
    s_http.setTimeout(config::kHttpTimeoutMs);
    s_http.addHeader("Content-Type", "application/json");
    s_http.addHeader(config::kCredentialHeader, credential.c_str());

    int code = s_http.POST(reinterpret_cast<uint8_t*>(const_cast<char*>(payload.data())), payload.size());
    r.status = code;
    if (code <= 0) {
        String problem = s_http.errorToString(code);
        r.problem = problem.length() ? problem.c_str() : "falha HTTP sem detalhe";
        s_http.end();
        return r;
    }

    int size = s_http.getSize();
    if (size > static_cast<int>(config::kMaxResponseBytes)) {
        r.status = -102;
        r.problem = "resposta grande demais";
    } else {
        String body = s_http.getString();
        if (body.length() > config::kMaxResponseBytes) {
            r.status = -102;
            r.problem = "resposta grande demais";
        } else {
            r.body.assign(body.c_str(), body.length());
        }
    }
    String retry = s_http.header("Retry-After");
    if (retry.length()) {
        r.retry_after_ms = static_cast<uint32_t>(strtoul(retry.c_str(), nullptr, 10)) * 1000UL;
    }
    s_http.end();
    return r;
}

FailureKind classify_failure(const HttpResult &r)
{
    if (r.status <= 0) {
        return FailureKind::NETWORK;
    }
    if (r.status == 401) {
        return FailureKind::AUTH;
    }
    if (r.status == 429) {
        return FailureKind::RATE_LIMIT;
    }
    if (r.status >= 500) {
        return FailureKind::SERVER;
    }
    return FailureKind::BAD_REQUEST;
}

}
