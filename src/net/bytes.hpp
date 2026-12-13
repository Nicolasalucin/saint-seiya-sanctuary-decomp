// Enteros en little endian, escritos y leidos de a un byte: el paquete es igual en cualquier equipo. Lo usan Session y Lobby.
#pragma once

#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

namespace net {

class ByteWriter {
public:
    void u8(std::uint8_t v) { out.push_back(v); }
    void u16(std::uint16_t v) { put(v, 2); }
    void u32(std::uint32_t v) { put(v, 4); }
    void u64(std::uint64_t v) { put(v, 8); }
    std::vector<std::uint8_t> out;

private:
    void put(std::uint64_t v, int bytes) {
        for (int i = 0; i < bytes; ++i) out.push_back(static_cast<std::uint8_t>(v >> 8 * i));
    }
};

// Lo que llega es de cualquiera: pasarse del final da ceros y deja ok = false.
class ByteReader {
public:
    explicit ByteReader(const std::vector<std::uint8_t> &data) : data_(data) {}
    std::uint8_t u8() { return static_cast<std::uint8_t>(get(1)); }
    std::uint16_t u16() { return static_cast<std::uint16_t>(get(2)); }
    std::uint32_t u32() { return static_cast<std::uint32_t>(get(4)); }
    std::uint64_t u64() { return get(8); }
    bool ok = true;
    bool complete() const { return ok && at_ == data_.size(); }

private:
    std::uint64_t get(std::size_t bytes) {
        if (data_.size() - at_ < bytes) return ok = false, at_ = data_.size(), 0;
        std::uint64_t v = 0;
        for (std::size_t i = 0; i < bytes; ++i) v |= std::uint64_t{data_[at_++]} << 8 * i;
        return v;
    }
    const std::vector<std::uint8_t> &data_;
    std::size_t at_ = 0;
};

inline std::uint32_t random_id() {  // nunca 0
    std::random_device device;
    for (;;)
        if (const std::uint32_t v = device()) return v;
}

}  // namespace net
