// G3 redirect dispatch tests: mode parsing, entry-point table, install target and
// indirect-entry diagnostics without the recompiled runtime.
#include <cstdio>
#include <set>
#include <string>
#include <vector>

#include "adhoc/gtts_redirect.hpp"

using namespace gt::adhoc;

static int g_failures = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

struct RecordingTarget final : RedirectTarget {
    struct Install { std::string id; AdhocVmMode mode; std::string name; std::uint32_t addr; };
    std::vector<Install> installs;
    std::vector<std::string> indirects;
    bool install(const VmEntryPoint& entry, AdhocVmMode mode, const std::string& wrapper_name) override {
        installs.push_back({entry.id, mode, wrapper_name, entry.runtime_address()});
        return true;
    }
    void report_unsupported_indirect(std::uint32_t runtime_address, const std::string& diagnostic) override {
        char b[32];
        std::snprintf(b, sizeof(b), "0x%08x", runtime_address);
        indirects.push_back(std::string(b) + ":" + diagnostic);
    }
};

static void test_mode_parsing() {
    CHECK(parse_adhoc_vm_mode("gtts") == AdhocVmMode::Gtts);
    CHECK(parse_adhoc_vm_mode("readable") == AdhocVmMode::Readable);
    CHECK(parse_adhoc_vm_mode("recompiled") == AdhocVmMode::Recompiled);
    CHECK(!parse_adhoc_vm_mode("auto").has_value());
    CHECK(!parse_adhoc_vm_mode("").has_value());
    CHECK(std::string(adhoc_vm_mode_name(AdhocVmMode::Gtts)) == "gtts");
    CHECK(std::string(adhoc_vm_mode_name(AdhocVmMode::Readable)) == "readable");
    CHECK(std::string(adhoc_vm_mode_name(AdhocVmMode::Recompiled)) == "recompiled");
    CHECK(mode_allowed_in_runtime(AdhocVmMode::Recompiled));
    CHECK(mode_allowed_in_runtime(AdhocVmMode::Gtts));
    CHECK(mode_allowed_in_runtime(AdhocVmMode::Readable));
    CHECK(mode_allowed_standalone(AdhocVmMode::Gtts));
    CHECK(mode_allowed_standalone(AdhocVmMode::Readable));
    CHECK(!mode_allowed_standalone(AdhocVmMode::Recompiled));
    CHECK(!mode_rejection_reason(AdhocVmMode::Recompiled, true).empty());
    CHECK(mode_rejection_reason(AdhocVmMode::Gtts, true).empty());
}

static void test_entry_point_table() {
    const auto& table = vm_entry_points();
    CHECK(table.size() == 9);
    std::set<std::string> ids;
    for (const auto& entry : table) {
        CHECK(entry.id != nullptr && entry.description != nullptr);
        CHECK(ids.insert(entry.id).second);
        CHECK(entry.runtime_address() == kPspUserLoadBase + entry.elf_address);
        CHECK(find_entry_point(entry.id) == &entry);
        CHECK(find_entry_by_elf_address(entry.elf_address) == &entry);
        CHECK(find_entry_by_runtime_address(entry.runtime_address()) == &entry);
    }
    CHECK(find_entry_point("load_file") != nullptr);
    CHECK(find_entry_point("load_file")->elf_address == 0x002987b8u);
    CHECK(find_entry_point("load_string")->elf_address == 0x00298998u);
    CHECK(find_entry_point("thread_ctor")->elf_address == 0x0025e9fcu);
    CHECK(find_entry_point("thread_new")->elf_address == 0x0025eab8u);
    CHECK(find_entry_point("group_runner")->elf_address == 0x0025d018u);
    CHECK(find_entry_point("thread_run")->elf_address == 0x0025ff1cu);
    CHECK(find_entry_point("vm_step")->elf_address == 0x0025fc5cu);
    CHECK(find_entry_point("call_code")->elf_address == 0x0025edc8u);
    CHECK(find_entry_point("error_notify")->elf_address == 0x0025e908u);
    CHECK(find_entry_point("no_such_entry") == nullptr);
}

static void test_install_table() {
    for (AdhocVmMode mode : {AdhocVmMode::Gtts, AdhocVmMode::Readable}) {
        RecordingTarget target;
        auto result = install_redirect_table(target, mode);
        CHECK(result.ok());
        CHECK(result.installed == static_cast<int>(vm_entry_points().size()));
        CHECK(target.installs.size() == vm_entry_points().size());
        for (const auto& inst : target.installs) {
            CHECK(inst.mode == mode);
            CHECK(inst.name.find("gtts_redirect_") == 0);
            CHECK(find_entry_by_runtime_address(inst.addr) != nullptr);
        }
    }
    RecordingTarget oracle_target;
    auto oracle_result = install_redirect_table(oracle_target, AdhocVmMode::Recompiled);
    CHECK(oracle_result.ok());
    CHECK(oracle_result.installed == 0);
    CHECK(oracle_target.installs.empty());
}

static void test_indirect_diagnostics() {
    const auto* load_file = find_entry_point("load_file");
    CHECK(load_file != nullptr);
    auto ok_gtts = diagnose_indirect_vm_call(AdhocVmMode::Gtts, load_file->runtime_address());
    CHECK(ok_gtts.handled && ok_gtts.diagnostic.empty());
    auto ok_oracle = diagnose_indirect_vm_call(AdhocVmMode::Recompiled, 0x08aa0000u);
    CHECK(ok_oracle.handled);
    auto bad = diagnose_indirect_vm_call(AdhocVmMode::Gtts, 0x08aa1234u);
    CHECK(!bad.handled);
    CHECK(bad.diagnostic.find("0x08aa1234") != std::string::npos);
    CHECK(bad.diagnostic.find("gtts") != std::string::npos);
    auto bad_readable = diagnose_indirect_vm_call(AdhocVmMode::Readable, 0x08aa1234u);
    CHECK(!bad_readable.handled);
    CHECK(bad_readable.diagnostic.find("readable") != std::string::npos);
}

int main() {
    test_mode_parsing();
    test_entry_point_table();
    test_install_table();
    test_indirect_diagnostics();
    if (g_failures != 0) {
        std::fprintf(stderr, "gtts_redirect_tests: %d failure(s)\n", g_failures);
        return 1;
    }
    std::printf("gtts_redirect_tests: ok\n");
    return 0;
}
