// Define constantes gerais usadas na configuração do firmware.
#pragma once

#include <stddef.h>
#include <stdint.h>
#include <time.h>

#ifndef ZEPHORA_FIRMWARE_VERSION
#define ZEPHORA_FIRMWARE_VERSION "1.0.0"
#endif
namespace zephora::config {

// GPIO 0 é o botão BOOT nas placas DevKit; a pressão longa também restaura o módulo.
constexpr int kButtonPin = 0;
constexpr uint32_t kPortalHoldMs = 5000;
constexpr uint32_t kFactoryResetHoldMs = 15000;

// LED de status; -1 desativa e GPIO 2 é o LED azul de muitas placas DevKit.
constexpr int kStatusLedPin = 2;

constexpr uint32_t kPortalIdleRebootMs = 10UL * 60UL * 1000UL;
constexpr uint32_t kRebootDelayMs = 1500;

constexpr uint32_t kWifiConnectTimeoutMs = 20000;
constexpr uint32_t kWifiRestartAfterOfflineMs = 10UL * 60UL * 1000UL;
constexpr uint32_t kHttpTimeoutMs = 8000;
constexpr uint32_t kNtpRetryMs = 60000;
constexpr size_t kMaxResponseBytes = 8192;
constexpr time_t kMinValidEpoch = 1735689600;

constexpr const char* kDefaultServerUrl =
    "https://zephora-api-gnfbf8dwd7dkckf6.mexicocentral-01.azurewebsites.net";
constexpr const char* kSyncPath = "/api/device-sync";
constexpr const char* kCredentialHeader = "X-ESP32-Credential";

}
