// Carrega e salva configurações, credenciais e ajustes de aparelhos na memória persistente.
#include <Arduino.h>
#include <Preferences.h>
#include <esp_random.h>

#include "settings_store.hpp"
#include "../core/credential.hpp"
#include "log.hpp"

namespace zephora::settings {

static constexpr const char* s_namespace = "zephora";

static std::string channel_key(const char* channel_id)
{
    uint32_t hash = 2166136261u;
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(channel_id);
            p && *p; ++p) {
        hash ^= *p;
        hash *= 16777619u;
    }
    char key[12];
    snprintf(key, sizeof(key), "exec_%08x", static_cast<unsigned int>(hash));
    return key;
}

bool save_channel_execution_config(const char* channel_id, const char* json)
{
    if (!channel_id || !*channel_id || !json) {
        return false;
    }
    Preferences p;
    if (!p.begin("zephora_exec", false)) {
        return false;
    }
    const std::string key = channel_key(channel_id);
    bool ok = p.putString(key.c_str(), json) > 0;
    if (ok) {
        ok = std::string(p.getString(key.c_str(), "").c_str()) == json;
    }
    p.end();
    return ok;
}

bool load_channel_execution_config(const char* channel_id, std::string &json)
{
    if (!channel_id || !*channel_id) {
        return false;
    }
    Preferences p;
    if (!p.begin("zephora_exec", true)) {
        return false;
    }
    const std::string key = channel_key(channel_id);
    json = p.getString(key.c_str(), "").c_str();
    p.end();
    return !json.empty();
}

bool load(Settings &s)
{
    Preferences p;
    if (!p.begin(s_namespace, false)) {
        ZLOG("Falha ao abrir NVS para carregar configuracoes");
        return false;
    }
    s.ssid = p.getString("ssid", "").c_str();
    s.wifi_password = p.getString("pass", "").c_str();
    s.credential = p.getString("cred", "").c_str();
    p.end();
    return true;
}

bool save_network(Settings &s, const std::string &ssid, const std::string &password)
{
    Preferences p;
    if (!p.begin(s_namespace, false)) {
        return false;
    }
    bool ok = p.putString("ssid", ssid.c_str()) > 0 || ssid.empty();
    ok = ok && (p.putString("pass", password.c_str()) > 0 || password.empty());
    if (ok) {
        ok = std::string(p.getString("ssid", "").c_str()) == ssid &&
             std::string(p.getString("pass", "").c_str()) == password;
    }
    p.end();
    if (ok) {
        s.ssid = ssid;
        s.wifi_password = password;
    }
    return ok;
}

bool ensure_credential(Settings &s)
{
    if (is_valid_credential(s.credential)) {
        return true;
    }
    uint8_t bytes[32];
    esp_fill_random(bytes, sizeof(bytes));
    const std::string credential = credential_from_bytes(bytes, sizeof(bytes));
    Preferences p;
    if (!p.begin(s_namespace, false)) {
        ZLOG("Falha ao abrir NVS para salvar credencial do modulo");
        return false;
    }
    bool ok = p.putString("cred", credential.c_str()) > 0;
    if (ok) {
        ok = std::string(p.getString("cred", "").c_str()) == credential;
    }
    p.end();
    if (!ok) {
        ZLOG("Falha ao persistir credencial do modulo");
        return false;
    }
    s.credential = credential;
    ZLOG("Credencial nova gerada");
    return true;
}

void request_portal()
{
    Preferences p;
    p.begin(s_namespace, false);
    p.putBool("portal", true);
    p.end();
}

bool take_portal_request()
{
    Preferences p;
    p.begin(s_namespace, false);
    bool requested = p.getBool("portal", false);
    if (requested) {
        p.remove("portal");
    }
    p.end();
    return requested;
}

void factory_reset()
{
    Preferences p;
    p.begin(s_namespace, false);
    p.clear();
    p.end();
    Preferences execution;
    execution.begin("zephora_exec", false);
    execution.clear();
    execution.end();
}

}
