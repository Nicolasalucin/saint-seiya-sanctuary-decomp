#include "net/socket.hpp"
#include "net/stun.hpp"

#include <algorithm>
#include <charconv>
#include <cstring>
#include <stdexcept>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <ifaddrs.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace net {
namespace {

#ifdef _WIN32
using Handle = SOCKET;
using Length = int;
void start() {
    static const int result = [] {
        WSADATA data;
        return WSAStartup(MAKEWORD(2, 2), &data);
    }();
    if (result) throw std::runtime_error("no se pudo iniciar la red (WSAStartup " + std::to_string(result) + ")");
}
void close_handle(Handle h) { closesocket(h); }
int last_error() { return WSAGetLastError(); }
bool unblock(Handle h) {
    u_long on = 1;
    if (ioctlsocket(h, FIONBIO, &on)) return false;
    // Sin esto, un ICMP "puerto cerrado" del otro equipo hace fallar las lecturas siguientes (WSAECONNRESET).
    constexpr DWORD kConnReset = 0x9800000C;  // SIO_UDP_CONNRESET
    BOOL off = FALSE;
    DWORD got = 0;
    WSAIoctl(h, kConnReset, &off, sizeof off, nullptr, 0, &got, nullptr, nullptr);
    return true;
}
#else
using Handle = int;
using Length = socklen_t;
constexpr Handle INVALID_SOCKET = -1;
void start() {}
void close_handle(Handle h) { ::close(h); }
int last_error() { return errno; }
bool unblock(Handle h) { return fcntl(h, F_SETFL, fcntl(h, F_GETFL, 0) | O_NONBLOCK) == 0; }
#endif

sockaddr_in native(const Address &a) {
    sockaddr_in s{};
    s.sin_family = AF_INET;
    s.sin_addr.s_addr = htonl(a.ip);
    s.sin_port = htons(a.port);
    return s;
}

Address portable(const sockaddr_in &s) { return {ntohl(s.sin_addr.s_addr), ntohs(s.sin_port)}; }

}

std::string text(const Address &a) {
    std::string out;
    for (int shift = 24; shift >= 0; shift -= 8) out += std::to_string(a.ip >> shift & 255) + (shift ? "." : ":");
    return out + std::to_string(a.port);
}

std::optional<Address> parse_address(const std::string &text, std::uint16_t default_port) {
    Address a{0, default_port};
    const char *at = text.data(), *const end = at + text.size();
    const auto number = [&](unsigned most, unsigned &value) {
        const auto r = std::from_chars(at, end, value);
        if (r.ec != std::errc{} || r.ptr == at || value > most) return false;
        at = r.ptr;
        return true;
    };
    for (int i = 0; i < 4; ++i) {
        unsigned part = 0;
        if ((i && (at == end || *at++ != '.')) || !number(255, part)) return std::nullopt;
        a.ip = a.ip << 8 | part;
    }
    if (at != end) {
        unsigned port = 0;
        if (*at++ != ':' || !number(65535, port) || at != end) return std::nullopt;
        a.port = static_cast<std::uint16_t>(port);
    }
    if (!a.ip || !a.port) return std::nullopt;
    return a;
}

std::uint32_t local_ip() {
    try {
        start();
    } catch (const std::exception &) {
        return 0;
    }
    const Handle h = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (h == INVALID_SOCKET) return 0;
    // connect() en UDP solo elige la interfaz de salida; la dirección es de documentación (RFC 5737) y no sale ningún paquete.
    const sockaddr_in out = native({0xC0000201, 9});
    sockaddr_in own{};
    Length size = sizeof own;
    const bool ok = !::connect(h, reinterpret_cast<const sockaddr *>(&out), sizeof out) && !::getsockname(h, reinterpret_cast<sockaddr *>(&own), &size);
    close_handle(h);
    return ok ? portable(own).ip : 0;
}

// "nombre:puerto" o "ip:puerto"; el puerto es obligatorio. Con un nombre consulta el DNS y bloquea: llamarlo fuera del hilo del juego.
std::optional<Address> resolve(const std::string &host_and_port) {
    const std::size_t colon = host_and_port.rfind(':');
    if (colon == std::string::npos || colon == 0) return std::nullopt;
    unsigned port = 0;
    const char *first = host_and_port.data() + colon + 1, *last = host_and_port.data() + host_and_port.size();
    if (const auto r = std::from_chars(first, last, port); r.ec != std::errc{} || r.ptr != last || !port || port > 65535) return std::nullopt;
    if (auto a = parse_address(host_and_port, 0)) return a;
    try {
        start();
    } catch (const std::exception &) {
        return std::nullopt;
    }
    addrinfo hints{}, *found = nullptr;
    hints.ai_family = AF_INET, hints.ai_socktype = SOCK_DGRAM;
    if (::getaddrinfo(host_and_port.substr(0, colon).c_str(), nullptr, &hints, &found) || !found) return std::nullopt;
    std::optional<Address> out;
    for (const addrinfo *i = found; i && !out; i = i->ai_next)
        if (i->ai_family == AF_INET && i->ai_addrlen >= sizeof(sockaddr_in))
            out = Address{portable(*reinterpret_cast<const sockaddr_in *>(i->ai_addr)).ip, static_cast<std::uint16_t>(port)};
    ::freeaddrinfo(found);
    return out;
}

UdpSocket::UdpSocket(std::uint16_t port) {
    start();
    const Handle h = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (h == INVALID_SOCKET) throw std::runtime_error("no se pudo crear el socket UDP (error " + std::to_string(last_error()) + ")");
    sockaddr_in own = native({0, port});
    Length size = sizeof own;
    if (!unblock(h) || ::bind(h, reinterpret_cast<const sockaddr *>(&own), sizeof own) || ::getsockname(h, reinterpret_cast<sockaddr *>(&own), &size)) {
        const int why = last_error();
        close_handle(h);
        throw std::runtime_error("no se pudo usar el puerto UDP " + std::to_string(port) + " (error " + std::to_string(why) + ")");
    }
    handle_ = static_cast<std::uintptr_t>(h);
    port_ = portable(own).port;
    // Para la busqueda en la red local (Quick Match): sin esto no sale un envio a 255.255.255.255.
    int on = 1;
    (void)::setsockopt(h, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char *>(&on), sizeof on);
}

namespace {
// La difusion de cada red a la que esta conectado el equipo. Windows manda 255.255.255.255 por una sola placa, y con una VPN encendida es la de la VPN.
std::vector<std::uint32_t> networks([[maybe_unused]] Handle h) {
    std::vector<std::uint32_t> out;
    const auto add = [&](std::uint32_t ip, std::uint32_t mask) {
        const std::uint32_t all = ip | ~mask;
        if (ip && ~mask > 1 && std::find(out.begin(), out.end(), all) == out.end()) out.push_back(all);
    };
#ifdef _WIN32
    INTERFACE_INFO list[32];
    DWORD got = 0;
    if (WSAIoctl(h, SIO_GET_INTERFACE_LIST, nullptr, 0, list, sizeof list, &got, nullptr, nullptr)) return out;
    for (DWORD i = 0; i < got / sizeof *list; ++i)
        if ((list[i].iiFlags & IFF_UP) && !(list[i].iiFlags & (IFF_LOOPBACK | IFF_POINTTOPOINT)))
            add(portable(list[i].iiAddress.AddressIn).ip, portable(list[i].iiNetmask.AddressIn).ip);
#elif defined(__ANDROID__) && __ANDROID_API__ < 24  // getifaddrs es de Android 7
    char room[4096];
    ifconf all{};
    all.ifc_len = sizeof room, all.ifc_buf = room;
    if (ioctl(h, SIOCGIFCONF, &all)) return out;
    for (std::size_t at = 0; at + sizeof(ifreq) <= static_cast<std::size_t>(all.ifc_len); at += sizeof(ifreq)) {
        ifreq one;
        std::memcpy(&one, room + at, sizeof one);
        if (one.ifr_addr.sa_family != AF_INET) continue;
        const std::uint32_t ip = portable(*reinterpret_cast<const sockaddr_in *>(&one.ifr_addr)).ip;
        if (!ioctl(h, SIOCGIFFLAGS, &one) && (one.ifr_flags & IFF_UP) && (one.ifr_flags & IFF_BROADCAST) && !ioctl(h, SIOCGIFNETMASK, &one))
            add(ip, portable(*reinterpret_cast<const sockaddr_in *>(&one.ifr_netmask)).ip);
    }
#else
    ifaddrs *list = nullptr;
    if (getifaddrs(&list)) return out;
    for (const ifaddrs *i = list; i; i = i->ifa_next)
        if (i->ifa_addr && i->ifa_netmask && i->ifa_addr->sa_family == AF_INET && (i->ifa_flags & IFF_UP) && (i->ifa_flags & IFF_BROADCAST))
            add(portable(*reinterpret_cast<const sockaddr_in *>(i->ifa_addr)).ip, portable(*reinterpret_cast<const sockaddr_in *>(i->ifa_netmask)).ip);
    freeifaddrs(list);
#endif
    return out;
}
}  // namespace

UdpSocket::~UdpSocket() { close_handle(static_cast<Handle>(handle_)); }

void UdpSocket::send(const Address &to, std::span<const std::uint8_t> data) {
    if (to.ip == kBroadcast.ip)
        for (const std::uint32_t network : networks(static_cast<Handle>(handle_))) send({network, to.port}, data);
    const sockaddr_in s = native(to);
    // Un envío que falla es un paquete perdido más: el protocolo repite.
    (void)::sendto(static_cast<Handle>(handle_), reinterpret_cast<const char *>(data.data()), static_cast<Length>(data.size()), 0, reinterpret_cast<const sockaddr *>(&s), sizeof s);
}

bool UdpSocket::receive(Address &from, std::vector<std::uint8_t> &data) {
    data.resize(2048);  // más grande que cualquier paquete nuestro: lo que se corta se descarta al leerlo
    sockaddr_in s{};
    Length size = sizeof s;
    const auto got = ::recvfrom(static_cast<Handle>(handle_), reinterpret_cast<char *>(data.data()), static_cast<Length>(data.size()), 0, reinterpret_cast<sockaddr *>(&s), &size);
    if (got < 0) {
#ifdef _WIN32
        if (last_error() == WSAEMSGSIZE) return data.clear(), from = portable(s), true;
#endif
        return false;
    }
    data.resize(static_cast<std::size_t>(got));
    from = portable(s);
    return true;
}

}
