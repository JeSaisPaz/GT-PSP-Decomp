// HLE shims: a native C caller (shim_caller.c) reaches the registered HLE functions through the
// generated gen_callee_<stub> shims and gets their results, including 64-bit returns and a 64-bit
// argument pair; calls appear in the HLE trace like recompiled import calls.
#include "guest_ram.hpp"
#include "arena_preinit.h"
#include "gt_native_hle.h"
#include "native_host.hpp"
#include "shim_caller.h"

#include "core/core.hpp"
#include "hle/hle.hpp"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

static int g_failures = 0;
#define CHECK(cond)                                                                    \
    do {                                                                               \
        if (!(cond)) {                                                                 \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                              \
        }                                                                              \
    } while (0)

int main(int argc, char **argv)
{
    if (const gt_arena_status st = gt_arena_verify_preinit(64ull << 20); st != GT_ARENA_OK) {
        std::fprintf(stderr, "arena reserve failed: %s\n", gt_arena_status_str(st));
        return 1;
    }
    namespace fs = std::filesystem;
    const fs::path dir = fs::temp_directory_path() / ("gt_native_shim_tests_" + std::to_string(::getpid()));
    fs::create_directories(dir / "disc");
    std::ofstream(dir / "disc" / "hello.txt", std::ios::binary) << "native shim test\n";
    const fs::path trace_path = dir / "trace.jsonl";

    auto rt = gt::native::make_arena_runtime(gt::native::kHleRamSmall);
    gt::native::NativeHost host(*rt);
    gt::core::g_log.open(dir / "run.log");
    gt::core::g_vfs.mount("disc0:", dir / "disc");
    gt::core::g_vfs_ready = true;
    gt::core::g_trace = std::make_unique<gt::trace::Writer>(trace_path.string(), "gt-native", "test", "shims");
    gt::core::g_trace->set_guest_memory(rt->memory().ram_view().data(), GT_ARENA_BASE, rt->memory().ram_view().size());
    gt::native::register_import_stubs(*rt);
    gt::hle::register_all(*rt);
    gt::core::g_virtual_time_ns = 0x123456789ABCull * 1000ull; // makes v1 of GetSystemTimeWide non-zero

    CHECK(gt_native_import_count == 329u);
    // Guest scratch in the user partition, as a real heap or stack buffer would be.
    char *scratch = reinterpret_cast<char *>(static_cast<std::uintptr_t>(0x08900000u));
    ShimCallerResults r{};
    shim_caller_run(scratch, &r);

    CHECK(r.time_low == 0x56789ABCu);
    CHECK(r.time_wide == 0x123456789ABCll);
    CHECK(r.fd >= 3);
    CHECK(r.size == 17);
    CHECK(r.seek == 7);
    CHECK(r.nread == 10);
    CHECK(std::strcmp(r.text, "shim test\n") == 0);
    CHECK(r.close == 0);
    // A host-image string is not guest memory: the HLE cannot read it (error or stop, never a file).
    CHECK(r.missing < 0 || rt->stopped());
    if (rt->stopped()) std::printf("  host-string open: %s\n", rt->stop_reason().c_str());

    gt::core::g_trace.reset();
    std::ifstream in(trace_path);
    std::stringstream ss;
    ss << in.rdbuf();
    const std::string trace = ss.str();
    CHECK(trace.find("\"name\":\"sceIoOpen\"") != std::string::npos);
    CHECK(trace.find("\"0\":\"disc0:/hello.txt\"") != std::string::npos); // string arg read from guest RAM
    CHECK(trace.find("\"name\":\"sceKernelGetSystemTimeWide\"") != std::string::npos);
    CHECK(trace.find("\"name\":\"sceIoRead\"") != std::string::npos);

    // With the PSP's memory full, a picture of 64x68 gets room above it, from the top. The renderer reads it as
    // 64x128, which has to stay inside of RAM: past the end it would draw no picture.
    gt::core::user_mem_init(0x08800000u, 0x0A000000u, 0x0C000000u);
    CHECK(gt::core::user_mem_alloc(0x0A000000u - 0x08804000u, false) == 0x08804000u);
    const std::uint32_t picture = gt::core::user_mem_alloc(0x140u + 64u * 4u * 72u, true);
    CHECK(picture > 0x0A000000u && picture + 0x140u + 64u * 4u * 128u <= 0x0C000000u);

    fs::remove_all(dir);
    std::printf("native_shim_tests: %s\n", g_failures == 0 ? "ok" : "FAILED");
    return g_failures == 0 ? 0 : 1;
}
