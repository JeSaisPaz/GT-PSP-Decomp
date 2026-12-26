// Clean-room PSP savedata mode-5 cipher (GT: SDK 5.x, secureVersion 0, game key).
// Written from the behaviour described in PPSSPP (GPL-2.0-or-later) and libkirk; no code of either is copied.
#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace gt::hle::savedata {

// The plaintext of an encrypted savedata file: the first 16 bytes are the
// cipher seed, the rest is mode-5 ciphertext (file size - 16 bytes plaintext).
bool mode5_decrypt(std::span<const std::uint8_t> file,
                   std::span<const std::uint8_t, 16> game_key,
                   std::vector<std::uint8_t>& plain);

// True if PARAM.SFO's SAVEDATA_PARAMS first byte marks an encrypted save.
bool sfo_encrypted(std::span<const std::uint8_t> sfo);

}  // namespace gt::hle::savedata
