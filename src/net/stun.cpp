#include "net/stun.hpp"

#include <algorithm>

namespace net {
namespace {

constexpr std::uint32_t kCookie = 0x2112A442;
constexpr std::uint16_t kBindingRequest = 0x0001, kBindingSuccess = 0x0101, kMapped = 0x0001, kXorMapped = 0x0020;

std::uint32_t be(const std::vector<std::uint8_t> &d, std::size_t at, int bytes) {
    std::uint32_t v = 0;
    for (int i = 0; i < bytes; ++i) v = v << 8 | d[at + static_cast<std::size_t>(i)];
    return v;
}

}  // namespace

std::vector<std::uint8_t> stun_request(const StunId &id) {
    std::vector<std::uint8_t> out = {0x00, 0x01, 0x00, 0x00, 0x21, 0x12, 0xA4, 0x42};
    static_assert(kBindingRequest == 0x0001 && kCookie == 0x2112A442);
    out.insert(out.end(), id.begin(), id.end());
    return out;
}

bool is_stun(const std::vector<std::uint8_t> &data) { return data.size() >= 20 && (data[0] & 0xC0) == 0 && be(data, 4, 4) == kCookie; }

std::optional<Address> stun_answer(const std::vector<std::uint8_t> &data, const StunId &id) {
    if (!is_stun(data) || be(data, 0, 2) != kBindingSuccess || !std::equal(id.begin(), id.end(), data.begin() + 8)) return std::nullopt;
    const std::size_t length = be(data, 2, 2);
    if (length % 4 || 20 + length > data.size()) return std::nullopt;
    std::optional<Address> plain;
    for (std::size_t at = 20; at + 4 <= 20 + length;) {
        const std::uint32_t type = be(data, at, 2), size = be(data, at + 2, 2);
        const std::size_t body = at + 4;
        if (body + size > 20 + length) return std::nullopt;
        if ((type == kXorMapped || type == kMapped) && size == 8 && data[body + 1] == 0x01) {
            Address a{be(data, body + 4, 4), static_cast<std::uint16_t>(be(data, body + 2, 2))};
            if (type == kXorMapped) {
                a.ip ^= kCookie, a.port ^= static_cast<std::uint16_t>(kCookie >> 16);
                return a;
            }
            plain = a;
        }
        at = body + (size + 3) / 4 * 4;
    }
    return plain;
}

}  // namespace net
