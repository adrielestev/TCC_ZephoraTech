// Declara a função que inicia o portal de configuração do ESP32.
#pragma once
#include "settings_store.hpp"

namespace zephora::portal {

[[noreturn]] void run(Settings &settings, bool already_configured);

}
