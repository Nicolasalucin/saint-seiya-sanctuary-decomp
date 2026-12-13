// El codigo de una sala: la direccion IPv4 y el puerto (48 bits) en base 32 de Crockford, con un caracter de control. No hay servidor que
// guarde salas, asi que el codigo es la direccion misma: 11 caracteres que se leen en voz alta sin confundir 0 con O ni 1 con I o L.
#pragma once

#include "net/socket.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace net {

inline constexpr std::size_t kCodeLength = 11;

std::string room_code(const Address &a);                          // "4K7M-2XPA-9R3": con guiones, para mostrar y copiar
std::optional<Address> parse_room_code(std::string_view text);    // guiones y espacios no cuentan; O es 0 e I y L son 1; sin control valido, nada
// Lo que escribe quien se une: un codigo o una direccion ("ip" o "ip:puerto").
std::optional<Address> parse_target(std::string_view text, std::uint16_t default_port);

}  // namespace net
