// Guest threads on fibers: native code creates and starts two threads through the HLE shims; they
// interleave on sceKernelDelayThread and a semaphore exactly as the HLE scheduler orders the
// recompiled build's threads (equal priority: FIFO on wake-up, signal does not preempt), with an
// alarm handler run synchronously by the HLE on idle0 making its own import.
#include "fiber_threads.h"
#include "guest_ram.hpp"
#include "arena_preinit.h"
#include "gt_native_fn.h"
#include "native_host.hpp"
#include "native_kernel.hpp"

#include "core/core.hpp"
#include "hle/hle.hpp"

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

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
    const fs::path dir = fs::temp_directory_path() / ("gt_native_fiber_tests_" + std::to_string(::getpid()));
    fs::create_directories(dir);
    const fs::path trace_path = dir / "trace.jsonl";

    auto rt = gt::native::make_arena_runtime(gt::native::kHleRamSmall);
    gt::native::NativeHost host(*rt);
    gt::core::g_log.open(dir / "run.log");
    gt::core::g_trace = std::make_unique<gt::trace::Writer>(trace_path.string(), "gt-native", "test", "fibers");
    gt::core::g_trace->set_guest_memory(rt->memory().ram_view().data(), GT_ARENA_BASE, rt->memory().ram_view().size());

    const GtNativeFnEntry table[] = {
        {FIBER_TEST_GUEST_START, reinterpret_cast<const void *>(&fiber_test_module_start)},
        {FIBER_TEST_GUEST_A, reinterpret_cast<const void *>(&fiber_test_thread_a)},
        {FIBER_TEST_GUEST_B, reinterpret_cast<const void *>(&fiber_test_thread_b)},
        {FIBER_TEST_GUEST_ALARM, reinterpret_cast<const void *>(&fiber_test_alarm_handler)},
    };
    CHECK(gt_native_fn_register(table, 4) == 0);
    gt::native::register_import_stubs(*rt);
    gt::hle::register_all(*rt);
    gt::native::register_native_functions(*rt);
    gt::native::KernelBoot boot{};
    boot.entry = FIBER_TEST_GUEST_START;
    gt::native::boot_kernel(*rt, boot);
    const std::int32_t root = gt::core::g_threads.current_uid;

    host.run();
    std::printf("  stop: %s\n", rt->stop_reason().c_str());
    CHECK(rt->stop_reason().find("no ready threads") != std::string::npos);

    // Event order without the alarm events (their position depends on charged host time).
    const FiberTestLog &log = fiber_test_log;
    std::vector<std::uint32_t> order;
    std::int32_t thread_a = -1, thread_b = -1;
    int alarms = 0;
    for (std::uint32_t i = 0; i < log.count; ++i) {
        const std::uint32_t c = log.code[i];
        std::printf("  %3u: event 0x%04x thread %d local 0x%08x\n", i, c, log.thread[i], log.local[i]);
        CHECK(log.local[i] >= gt::native::kFiberStackBase && log.local[i] < gt::native::kFiberStackEnd);
        if (c == 0xC0u) {
            ++alarms;
            CHECK(static_cast<std::uint32_t>(log.thread[i]) == gt::core::g_idle0_uid);
            continue;
        }
        if (c == 0x0A01u) thread_a = log.thread[i];
        if (c == 0x0B02u) thread_b = log.thread[i];
        order.push_back(c);
    }
    const std::vector<std::uint32_t> expected = {0x50u, 0x0A01u, 0xA0u, 0x0B02u, 0xB0u, 0xA1u, 0xB1u,
                                                 0xA2u, 0xB2u, 0xAAu, 0xBAu, 0xBBu, 0xABu};
    CHECK(order == expected);
    CHECK(alarms >= 1);
    CHECK(thread_a > 0 && thread_b > 0 && thread_a != thread_b && thread_a != root && thread_b != root);
    for (std::uint32_t i = 0; i < log.count; ++i) {
        const std::uint32_t c = log.code[i];
        if (c == 0x50u) CHECK(log.thread[i] == root);
        if ((c & 0xF0u) == 0xA0u || c == 0x0A01u) CHECK(log.thread[i] == thread_a);
        if ((c & 0xF0u) == 0xB0u || c == 0x0B02u) CHECK(log.thread[i] == thread_b);
    }
    using gt::core::ThreadState;
    CHECK(gt::core::g_threads.threads.at(thread_a).state == ThreadState::Completed);
    CHECK(gt::core::g_threads.threads.at(thread_b).state == ThreadState::Completed);
    CHECK(host.stats().fibers_peak <= 4u); // root, A, B, one synchronous-call fiber
    CHECK(host.stats().calls == 3u + static_cast<std::uint64_t>(alarms)); // root, A, B entries + handlers

    // HLE trace: thread entries are guest addresses even when native code passed a native one.
    gt::core::g_trace.reset();
    std::ifstream in(trace_path);
    std::stringstream ss;
    ss << in.rdbuf();
    const std::string trace = ss.str();
    std::size_t creates = 0, with_guest_entry = 0, pos = 0;
    while ((pos = trace.find("\"name\":\"sceKernelCreateThread\"", pos)) != std::string::npos) {
        ++creates;
        const std::size_t args = trace.find("\"args\":[", pos);
        const std::size_t comma = trace.find(',', args);
        const std::uint32_t a1 = static_cast<std::uint32_t>(std::stoul(trace.substr(comma + 1)));
        if (a1 == FIBER_TEST_GUEST_A || a1 == FIBER_TEST_GUEST_B) ++with_guest_entry;
        pos = comma;
    }
    CHECK(creates == 2u && with_guest_entry == 2u);
    CHECK(trace.find("\"name\":\"sceKernelWaitSema\"") != std::string::npos);
    CHECK(trace.find("\"name\":\"sceKernelSetAlarm\"") != std::string::npos);

    fs::remove_all(dir);
    std::printf("native_fiber_tests: %s (imports %llu, calls %llu, switches %llu)\n",
                g_failures == 0 ? "ok" : "FAILED", static_cast<unsigned long long>(host.stats().imports),
                static_cast<unsigned long long>(host.stats().calls),
                static_cast<unsigned long long>(host.stats().switches));
    return g_failures == 0 ? 0 : 1;
}
