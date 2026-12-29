// UDP sin bloqueo: Winsock2 en Windows y sockets BSD en lo demás. Solo IPv4.
#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace net {

struct Address {
    std::uint32_t ip = 0;  // orden del equipo: 127.0.0.1 es 0x7F000001
    std::uint16_t port = 0;
    friend bool operator==(const Address &, const Address &) = default;
};

std::string text(const Address &a);                        // "192.168.0.10:47201"
std::optional<Address> parse_address(const std::string &text, std::uint16_t default_port);  // "ip" o "ip:puerto", sin nombres
inline constexpr Address kBroadcast{0xFFFFFFFF, 0};               // con el puerto que haga falta: toda la red local
std::uint32_t local_ip();                                  // la de la red local; 0 si no hay. No manda nada

// Por dónde van los paquetes. Las pruebas ponen uno propio, con pérdidas y retrasos.
// MOD-HOOK: otro transporte (relay, otra red) se agrega derivando de Link; Lobby, Seeker y Session no cambian.
class Link {
public:
    virtual ~Link() = default;
    virtual void send(const Address &to, std::span<const std::uint8_t> data) = 0;
    virtual bool receive(Address &from, std::vector<std::uint8_t> &data) = 0;  // false: no hay nada más por ahora
};

class UdpSocket final : public Link {
public:
    explicit UdpSocket(std::uint16_t port);  // 0: cualquiera libre. Lanza std::runtime_error si no puede
    ~UdpSocket() override;
    UdpSocket(const UdpSocket &) = delete;
    UdpSocket &operator=(const UdpSocket &) = delete;
    std::uint16_t port() const { return port_; }
    void send(const Address &to, std::span<const std::uint8_t> data) override;
    bool receive(Address &from, std::vector<std::uint8_t> &data) override;

private:
    std::uintptr_t handle_;
    std::uint16_t port_ = 0;
};

}
