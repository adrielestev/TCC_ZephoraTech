// Carrega e salva configurações, credenciais e ajustes de aparelhos na memória persistente.
#include "settings_store.h"

#include <Arduino.h>
#include <Preferences.h>
#include <esp_random.h>

#include "../core/credential.h"
#include "log.h"

namespace zephora::settings {

static constexpr const char* kNs = "zephora";

static std::string channelKey(const char* channelId) {
  uint32_t hash = 2166136261u;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(channelId);
       p && *p; ++p) {
    hash ^= *p;
    hash *= 16777619u;
  }
  char key[12];
  snprintf(key, sizeof(key), "exec_%08x", static_cast<unsigned int>(hash));
  return key;
}

bool saveChannelExecutionConfig(const char* channelId, const char* json) {
  if (!channelId || !*channelId || !json) return false;
  Preferences p;
  if (!p.begin("zephora_exec", false)) return false;
  const std::string key = channelKey(channelId);
  bool ok = p.putString(key.c_str(), json) > 0;
  if (ok) ok = std::string(p.getString(key.c_str(), "").c_str()) == json;
  p.end();
  return ok;
}

bool loadChannelExecutionConfig(const char* channelId, std::string& json) {
  if (!channelId || !*channelId) return false;
  Preferences p;
  if (!p.begin("zephora_exec", true)) return false;
  const std::string key = channelKey(channelId);
  json = p.getString(key.c_str(), "").c_str();
  p.end();
  return !json.empty();
}

bool load(Settings& s) {
  Preferences p;
  if (!p.begin(kNs, false)) {
    ZLOG("Falha ao abrir NVS para carregar configuracoes");
    return false;
  }
  s.ssid = p.getString("ssid", "").c_str();
  s.wifiPassword = p.getString("pass", "").c_str();
  s.credential = p.getString("cred", "").c_str();
  p.end();
  return true;
}

bool saveNetwork(Settings& s, const std::string& ssid, const std::string& password) {
  Preferences p;
  if (!p.begin(kNs, false)) return false;
  bool ok = p.putString("ssid", ssid.c_str()) > 0 || ssid.empty();
  ok = ok && (p.putString("pass", password.c_str()) > 0 || password.empty());
  if (ok) {
    ok = std::string(p.getString("ssid", "").c_str()) == ssid &&
         std::string(p.getString("pass", "").c_str()) == password;
  }
  p.end();
  if (ok) { s.ssid = ssid; s.wifiPassword = password; }
  return ok;
}

bool ensureCredential(Settings& s) {
  if (isValidCredential(s.credential)) return true;
  uint8_t bytes[32];
  esp_fill_random(bytes, sizeof(bytes));
  const std::string credential = credentialFromBytes(bytes, sizeof(bytes));
  Preferences p;
  if (!p.begin(kNs, false)) {
    ZLOG("Falha ao abrir NVS para salvar credencial do modulo");
    return false;
  }
  bool ok = p.putString("cred", credential.c_str()) > 0;
  if (ok) ok = std::string(p.getString("cred", "").c_str()) == credential;
  p.end();
  if (!ok) {
    ZLOG("Falha ao persistir credencial do modulo");
    return false;
  }
  s.credential = credential;
  ZLOG("Credencial nova gerada");
  return true;
}

void requestPortal() {
  Preferences p;
  p.begin(kNs, false);
  p.putBool("portal", true);
  p.end();
}

bool takePortalRequest() {
  Preferences p;
  p.begin(kNs, false);
  bool requested = p.getBool("portal", false);
  if (requested) p.remove("portal");
  p.end();
  return requested;
}

void factoryReset() {
  Preferences p;
  p.begin(kNs, false);
  p.clear();
  p.end();
  Preferences execution;
  execution.begin("zephora_exec", false);
  execution.clear();
  execution.end();
}

}  // namespace zephora::settings
