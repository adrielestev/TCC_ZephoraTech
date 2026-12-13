// Declara a estrutura e a função usadas para validar o endereço do servidor.
#pragma once
#include <string>

namespace zephora {

struct ServerUrl {
    std::string sync_url(const char* path) const
    {
        return base + path;
    }

    bool https = false;
    std::string base;
};

bool parse_server_url(const std::string &input, ServerUrl &out, std::string* error = nullptr);

}
