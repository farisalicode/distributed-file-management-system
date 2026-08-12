#ifndef HASH_H
#define HASH_H

#include <cstdint>
#include <string>

std::uint64_t fnv1a64(const std::string &data);
std::string hashToHex(std::uint64_t value);
std::string hashFile(const std::string &path);

#endif
