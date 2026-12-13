// STUN (RFC 5389), lo justo para preguntar con que direccion publica ve Internet a nuestro puerto UDP: una "Binding Request" sin
// atributos y la respuesta con XOR-MAPPED-ADDRESS (o MAPPED-ADDRESS, de servidores viejos). Solo IPv4. La pregunta no lleva nada del jugador.
#pragma once

#include "net/socket.hpp"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace net {

using StunId = std::array<std::uint8_t, 12>;

std::vector<std::uint8_t> stun_request(const StunId &id);
bool is_stun(const std::vector<std::uint8_t> &data);  // por la "magic cookie": nunca es un paquete nuestro
std::optional<Address> stun_answer(const std::vector<std::uint8_t> &data, const StunId &id);

// "host:puerto" a una direccion IPv4, por DNS. Bloquea: llamarlo fuera del hilo del juego.
std::optional<Address> resolve(const std::string &host_and_port);

}  // namespace net
