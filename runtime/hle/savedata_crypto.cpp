// PSP savedata mode-5 AES helpers (see header). AES-128 ECB/CBC blocks come from
// OpenSSL, on Windows from the system's BCrypt; the mode-5 construction is implemented here.
#include "hle/savedata_crypto.hpp"

#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#else
#include <openssl/evp.h>
#endif
#include <cstring>
#include <memory>
#include <string_view>

namespace gt::hle::savedata {
namespace {
using Block = std::array<std::uint8_t, 16>;

// KIRK keyvault slots 16/18/100 (firmware constants used by savedata mode 5;
// same values libkirk/PPSSPP use for command 4/7 and the 1220 MAC).
constexpr Block kSlot16{0x32, 0x29, 0x5b, 0xd5, 0xea, 0xf7, 0xa3, 0x42,
                        0x16, 0xc8, 0x8e, 0x48, 0xff, 0x50, 0xd3, 0x71};
constexpr Block kSlot18{0x5d, 0xc7, 0x11, 0x39, 0xd0, 0x19, 0x38, 0xbc,
                        0x02, 0x7f, 0xdd, 0xdc, 0xb0, 0x83, 0x7d, 0x9d};
constexpr Block kSlot100{0x03, 0xb3, 0x02, 0xe8, 0x5f, 0xf3, 0x81, 0xb1,
                         0x3b, 0x8d, 0xaa, 0x2a, 0x90, 0xff, 0x5e, 0x61};
constexpr Block kK19CC{0x70, 0x44, 0xa3, 0xae, 0xef, 0x5d, 0xa5, 0xf2,
                       0x85, 0x7f, 0xf2, 0xd6, 0x94, 0xf5, 0x36, 0x3b};
constexpr Block kK19DC{0xec, 0x6d, 0x29, 0x59, 0x26, 0x35, 0xa5, 0x7f,
                       0x97, 0x2a, 0x0d, 0xbc, 0xa3, 0x26, 0x33, 0x00};

bool aes_cipher(const Block& key, std::span<const std::uint8_t> in,
                std::uint8_t* out, bool decrypt, bool cbc, const Block& iv) {
#ifdef _WIN32
    // The cipher handles stay open for the process.
    static const auto open = [](const wchar_t* mode, ULONG bytes) {
        BCRYPT_ALG_HANDLE alg = nullptr;
        if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0) != 0 ||
            BCryptSetProperty(alg, BCRYPT_CHAINING_MODE, reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(mode)), bytes, 0) != 0)
            alg = nullptr;
        return alg;
    };
    static const BCRYPT_ALG_HANDLE ecb_alg = open(BCRYPT_CHAIN_MODE_ECB, sizeof BCRYPT_CHAIN_MODE_ECB);
    static const BCRYPT_ALG_HANDLE cbc_alg = open(BCRYPT_CHAIN_MODE_CBC, sizeof BCRYPT_CHAIN_MODE_CBC);
    BCRYPT_KEY_HANDLE handle = nullptr;
    const auto bytes = [](const std::uint8_t* p) { return const_cast<PUCHAR>(p); };
    if (BCryptGenerateSymmetricKey(cbc ? cbc_alg : ecb_alg, &handle, nullptr, 0, bytes(key.data()), 16, 0) != 0) return false;
    Block chain = iv; // BCrypt updates it
    ULONG written = 0;
    const auto run = decrypt ? BCryptDecrypt : BCryptEncrypt;
    const auto status = run(handle, bytes(in.data()), static_cast<ULONG>(in.size()), nullptr, cbc ? chain.data() : nullptr,
                            cbc ? 16u : 0u, out, static_cast<ULONG>(in.size()), &written, 0);
    BCryptDestroyKey(handle);
    return status == 0 && written == in.size();
#else
    std::unique_ptr<EVP_CIPHER_CTX, decltype(&EVP_CIPHER_CTX_free)> ctx(
        EVP_CIPHER_CTX_new(), EVP_CIPHER_CTX_free);
    if (!ctx) return false;
    if (!EVP_CipherInit_ex(ctx.get(), cbc ? EVP_aes_128_cbc() : EVP_aes_128_ecb(),
                           nullptr, key.data(), cbc ? iv.data() : nullptr,
                           decrypt ? 0 : 1))
        return false;
    EVP_CIPHER_CTX_set_padding(ctx.get(), 0);
    int written = 0;
    if (!EVP_CipherUpdate(ctx.get(), out, &written, in.data(),
                          static_cast<int>(in.size())))
        return false;
    return written == static_cast<int>(in.size());
#endif
}

Block aes_ecb(const Block& key, Block in, bool decrypt) {
    Block out{};
    if (!aes_cipher(key, in, out.data(), decrypt, false, {})) out.fill(0);
    return out;
}

Block xor_block(Block a, const Block& b) {
    for (std::size_t i = 0; i < a.size(); ++i) a[i] ^= b[i];
    return a;
}
}  // namespace

bool mode5_decrypt(std::span<const std::uint8_t> file,
                   std::span<const std::uint8_t, 16> game_key,
                   std::vector<std::uint8_t>& plain) {
    if (file.size() <= 16u) return false;
    const std::size_t aligned = (file.size() + 15u) & ~std::size_t{15u};
    std::vector<std::uint8_t> padded(aligned, 0u);
    std::memcpy(padded.data(), file.data(), file.size());

    Block seed_in{};
    std::memcpy(seed_in.data(), game_key.data(), 16u);
    seed_in = xor_block(seed_in, kK19DC);
    seed_in = xor_block(seed_in, [&] {
        Block first{};
        std::memcpy(first.data(), padded.data(), 16u);
        return first;
    }());
    const Block seed = xor_block(aes_ecb(kSlot18, seed_in, true), kK19CC);

    const std::size_t body = aligned - 16u;
    const std::size_t blocks = body / 16u;
    std::vector<std::uint8_t> counters(body, 0u);
    for (std::size_t i = 0; i < blocks; ++i) {
        std::memcpy(counters.data() + i * 16u, seed.data(), 12u);
        const std::uint32_t n = static_cast<std::uint32_t>(i + 1u);
        counters[i * 16u + 12u] = static_cast<std::uint8_t>(n);
        counters[i * 16u + 13u] = static_cast<std::uint8_t>(n >> 8u);
        counters[i * 16u + 14u] = static_cast<std::uint8_t>(n >> 16u);
        counters[i * 16u + 15u] = static_cast<std::uint8_t>(n >> 24u);
    }
    std::vector<std::uint8_t> stream(body, 0u);
    const Block zero{};
    if (body != 0u && !aes_cipher(kSlot100, counters, stream.data(), true, true, zero))
        return false;

    const std::size_t out_len = file.size() - 16u;
    plain.resize(out_len);
    for (std::size_t i = 0; i < out_len; ++i)
        plain[i] = static_cast<std::uint8_t>(padded[16u + i] ^ stream[i]);
    return true;
}

bool sfo_encrypted(std::span<const std::uint8_t> sfo) {
    if (sfo.size() < 20u || sfo[0] != 0 || sfo[1] != 'P' || sfo[2] != 'S' || sfo[3] != 'F')
        return false;
    auto load32 = [&](std::size_t off) -> std::uint32_t {
        if (off + 4u > sfo.size()) return 0u;
        return static_cast<std::uint32_t>(sfo[off]) |
               (static_cast<std::uint32_t>(sfo[off + 1u]) << 8u) |
               (static_cast<std::uint32_t>(sfo[off + 2u]) << 16u) |
               (static_cast<std::uint32_t>(sfo[off + 3u]) << 24u);
    };
    const std::uint32_t key_table = load32(8u);
    const std::uint32_t data_table = load32(12u);
    const std::uint32_t count = load32(16u);
    for (std::uint32_t i = 0; i < count && 20u + (i + 1u) * 16u <= sfo.size(); ++i) {
        const std::size_t e = 20u + i * 16u;
        const std::uint32_t name_off = static_cast<std::uint32_t>(sfo[e]) |
                                       (static_cast<std::uint32_t>(sfo[e + 1u]) << 8u);
        const std::uint32_t size = load32(e + 4u);
        const std::uint32_t data_off = load32(e + 12u);
        const std::size_t name_pos = key_table + name_off;
        if (name_pos >= sfo.size()) continue;
        std::size_t end = name_pos;
        while (end < sfo.size() && sfo[end] != 0u) ++end;
        const std::string_view name(reinterpret_cast<const char*>(sfo.data() + name_pos), end - name_pos);
        if (name == "SAVEDATA_PARAMS" && size > 0u && data_table + data_off < sfo.size())
            return sfo[data_table + data_off] != 0u;
    }
    return false;
}

}  // namespace gt::hle::savedata
