#include "hash.h"

#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>

std::uint64_t fnv1a64(const std::string &data) {
    constexpr std::uint64_t offset = 14695981039346656037ULL;
    constexpr std::uint64_t prime = 1099511628211ULL;

    std::uint64_t hash = offset;

    for (unsigned char byte : data) {
        hash ^= byte;
        hash *= prime;
    }

    return hash;
}

std::string hashToHex(std::uint64_t value) {
    std::ostringstream output;
    output << std::hex << std::setw(16) << std::setfill('0') << value;
    return output.str();
}

std::string hashFile(const std::string &path) {
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        return {};
    }

    constexpr std::size_t bufferSize = 64 * 1024;
    std::array<char, bufferSize> buffer{};

    constexpr std::uint64_t offset = 14695981039346656037ULL;
    constexpr std::uint64_t prime = 1099511628211ULL;

    std::uint64_t hash = offset;

    while (file) {
        file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const std::streamsize count = file.gcount();

        for (std::streamsize i = 0; i < count; ++i) {
            hash ^= static_cast<unsigned char>(buffer[static_cast<std::size_t>(i)]);
            hash *= prime;
        }
    }

    return hashToHex(hash);
}
