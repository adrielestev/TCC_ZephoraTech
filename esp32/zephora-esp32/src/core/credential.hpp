// Cria e valida a credencial única do módulo ESP32.
#pragma once

#include <stddef.h>
#include <stdint.h>

#include <string>

namespace zephora {

inline std::string credential_from_bytes(const uint8_t* bytes, size_t n)
{
    static const char* s_hex = "0123456789abcdef";
    std::string out;
    out.reserve(n * 2);
    for (size_t i = 0; i < n; ++i) {
        out.push_back(s_hex[bytes[i] >> 4]);
        out.push_back(s_hex[bytes[i] & 0x0F]);
    }
    return out;
}

inline bool is_valid_credential(const std::string &c)
{
    if (c.size() < 32 || c.size() > 128) {
        return false;
    }
    for (char ch : c) {
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') ||
                  ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

}
