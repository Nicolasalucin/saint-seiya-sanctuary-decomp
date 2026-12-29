#include "net/code.hpp"

namespace net {
namespace {

// Base 32 sin I, L, O ni U (value() acepta I, L y O como 1, 1 y 0). Codigo: 10 digitos de direccion y 1 de control.
// MOD-HOOK: el alfabeto y el formato del codigo de sala; los dos lados tienen que usar el mismo.
constexpr std::string_view kDigits ="0123456789ABCDEFGHJKMNPQRSTVWXYZ";

int value(char c) {
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    if (c == 'O') c = '0';
    if (c == 'I' || c == 'L') c = '1';
    const std::size_t at = kDigits.find(c);
    return at == std::string_view::npos ? -1 : static_cast<int>(at);
}

// Cambia con un caracter cambiado o con dos vecinos cambiados de lugar, salvo que la diferencia sea 31 (un 0 por una Z o al reves).
std::uint32_t control(std::uint64_t bits) {
    std::uint32_t sum = 0;
    for (int i = 0; i < 10; ++i) sum += static_cast<std::uint32_t>(bits >> (45 - 5 * i) & 31) * static_cast<std::uint32_t>(i + 1);
    return sum % 31;  // 31 es primo y los pesos van de 1 a 10: solo se escapa una diferencia multiplo de 31
}

}  // namespace

std::string room_code(const Address &a) {
    const std::uint64_t bits = std::uint64_t{a.ip} << 16 | a.port;  // 48 bits; el primer caracter lleva 3
    std::string plain;
    for (int i = 0; i < 10; ++i) plain += kDigits[bits >> (45 - 5 * i) & 31];
    plain += kDigits[control(bits)];
    return plain.substr(0, 4) + '-' + plain.substr(4, 4) + '-' + plain.substr(8);
}

std::optional<Address> parse_room_code(std::string_view text) {
    std::uint64_t bits = 0;
    int count = 0, check = -1;
    for (const char c : text) {
        if (c == '-' || c == ' ') continue;
        const int v = value(c);
        if (v < 0 || count >= static_cast<int>(kCodeLength)) return std::nullopt;
        if (count == 0 && v > 7) return std::nullopt;  // seria mas de 48 bits
        if (count < 10) bits = bits << 5 | static_cast<std::uint64_t>(v);
        else check = v;
        ++count;
    }
    if (count != static_cast<int>(kCodeLength) || check != static_cast<int>(control(bits))) return std::nullopt;
    const Address a{static_cast<std::uint32_t>(bits >> 16), static_cast<std::uint16_t>(bits & 0xFFFF)};
    if (!a.ip || !a.port) return std::nullopt;
    return a;
}

std::optional<Address> parse_target(std::string_view text, std::uint16_t default_port) {
    if (auto a = parse_address(std::string(text), default_port)) return a;
    return parse_room_code(text);
}

}  // namespace net
