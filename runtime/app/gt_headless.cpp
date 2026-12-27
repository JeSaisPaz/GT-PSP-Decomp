// GT headless app (lcs-recomp + runtime/core + runtime/hle).
#include "core/core.hpp"
#include "hle/hle.hpp"
#include "ge/ge.hpp"
#include "ge/recording.hpp"
#include "ge/softraster/softraster.hpp"
#include "tools/ge/softraster.hpp"
#include "adhoc/gtts_redirect.hpp"
#if __has_include("adhoc/recompiled_oracle.hpp")
#include "adhoc/recompiled_oracle.hpp"
#endif
#if __has_include("adhoc/route_trace.hpp") && __has_include("adhoc/route_trace.cpp")
#include "adhoc/route_trace.hpp"
#define GT_HAVE_ROUTE_TRACE 1
#endif
#ifdef __linux__
#include "app/headless_control.hpp"
#endif
#include "app/launch_options.hpp"
#include "mod/pc_natives_recompiled.hpp"
#include "platform/pc_settings.hpp"
#include "mod/mod_host.hpp"
using namespace gt::core;
#ifdef GT_CAPTURE
// Capture builds only (runtime/app/capture_probe.cpp, GT_CAPTURE=1 build_gt.sh). A define, not a
// weak symbol: weak-undefined functions are unreliable on mingw/PE.
extern "C" bool gt_capture_install(psprecomp::Runtime *rt, psprecomp::Runtime::RawHookPrologueFn prev,
                                   std::uint32_t image_lo, std::uint32_t image_hi);
#endif
// Automatic trace checkpoints: first post-movie title card and first full menu.
static bool g_auto_title_done = false;
static bool g_auto_menu_done = false;
static int g_auto_menu_streak = 0;

// --ram SIZE: bytes, or a K/M/G suffix. Guest RAM is [0x08000000, +SIZE); GuestMemory accepts the
// PSP's 32 MiB or the PSP-2000's 64 MiB. gt_native --ram 32M/64M gives its HLE the same window.
static bool parse_ram_size(std::string_view text, std::uint32_t *out) {
    std::uint64_t value = 0;
    std::size_t i = 0;
    for (; i < text.size() && text[i] >= '0' && text[i] <= '9'; ++i) value = value * 10u + (text[i] - '0');
    if (i == 0) return false;
    const std::string_view suffix = text.substr(i);
    if (suffix == "K" || suffix == "k") value <<= 10;
    else if (suffix == "M" || suffix == "m") value <<= 20;
    else if (suffix == "G" || suffix == "g") value <<= 30;
    else if (!suffix.empty()) return false;
    if (value != (32ull << 20) && value != (64ull << 20)) return false;
    *out = static_cast<std::uint32_t>(value);
    return true;
}

int main(int argc, char **argv) {
    std::uint32_t ram_size = 32u * 1024u * 1024u; // default unchanged: the PSP's 32 MiB
    std::uint64_t max_dispatches = std::numeric_limits<std::uint64_t>::max();
    bool no_pace = false;
    if (const char *backend_env = std::getenv("GT_GE_BACKEND"); backend_env != nullptr && *backend_env != '\0')
        g_ge_backend_name = backend_env;
    std::uint64_t stop_at_us = 0;
    std::uint32_t ge_threads = 0;
    std::vector<std::pair<std::uint64_t, std::string>> dump_frames;
    std::vector<std::pair<std::uint64_t, std::string>> state_at;
#ifdef __linux__
    std::unique_ptr<gt::app::HeadlessControl> control;
#endif
    gt::adhoc::AdhocVmMode adhoc_vm_mode = gt::adhoc::AdhocVmMode::Recompiled;
    std::string adhoc_oracle_fixture, adhoc_oracle_module, adhoc_oracle_entry;
    std::string adhoc_oracle_trace, adhoc_oracle_patch = "0101";
    std::string adhoc_trace_json;
    gt::app::LaunchOptions launch;
    launch.log = "work/recomp/logs/run.log";
    std::vector<char *> host_argv;
    std::string launch_error;
    if (!gt::app::parse_launch_args(argc, argv, &launch, &host_argv, &launch_error)) {
        std::cerr << launch_error << "\n";
        return 2;
    }
    if (!launch.ge_backend.empty()) g_ge_backend_name = launch.ge_backend;
    const auto &elf_path = launch.elf;
    const auto &game_root = launch.game;
    const auto &log_path = launch.log;
    argc = static_cast<int>(host_argv.size());
    argv = host_argv.data();
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--ram" && i + 1 < argc) {
            if (!parse_ram_size(argv[++i], &ram_size)) {
                std::cerr << "--ram expects 32M or 64M\n";
                return 2;
            }
        }
        else if (arg == "--max-dispatches" && i + 1 < argc) max_dispatches = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--max-seconds" && i + 1 < argc) g_wall_limit = std::strtod(argv[++i], nullptr);
        else if (arg == "--dump-dir" && i + 1 < argc) g_dump_dir = argv[++i];
        else if (arg == "--trace" && i + 1 < argc) g_trace_path = argv[++i];
        else if (arg == "--trace-max-calls" && i + 1 < argc) g_trace_max_calls = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--trace-first-reads") g_trace_stop_after_first_reads = true;
        else if (arg == "--keep-running") g_stop_on_first_ge = false;
        else if (arg == "--no-pace") no_pace = true;
#ifdef __linux__
        else if (arg == "--control" && i + 1 < argc) control = std::make_unique<gt::app::HeadlessControl>(argv[++i]);
#endif
        else if (arg == "--ge-threads" && i + 1 < argc) ge_threads = static_cast<std::uint32_t>(std::strtoul(argv[++i], nullptr, 0));
        else if (arg == "--stop-at-us" && i + 1 < argc) stop_at_us = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--input-script" && i + 1 < argc) {
            if (!load_scripted_inputs(argv[++i])) std::cerr << "failed to read input script\n";
        }
        else if (arg == "--dump-frame-at" && i + 1 < argc) {
            const std::string spec = argv[++i];
            const auto colon = spec.find(':');
            if (colon != std::string::npos)
                dump_frames.emplace_back(std::strtoull(spec.substr(0, colon).c_str(), nullptr, 0),
                                         spec.substr(colon + 1));
        }
        else if ((arg == "--state-at" || arg == "--trace-state-at") && i + 1 < argc) {
            const std::string spec = argv[++i];
            const auto colon = spec.find(':');
            if (colon != std::string::npos)
                state_at.emplace_back(std::strtoull(spec.substr(0, colon).c_str(), nullptr, 0),
                                      spec.substr(colon + 1));
        }
        else if (arg == "--adhoc-oracle-fixture" && i + 1 < argc) {
            adhoc_oracle_fixture = argv[++i];
        }
        else if (arg == "--adhoc-oracle-module" && i + 1 < argc) {
            adhoc_oracle_module = argv[++i];
        }
        else if (arg == "--adhoc-oracle-entry" && i + 1 < argc) {
            adhoc_oracle_entry = argv[++i];
        }
        else if (arg == "--trace-json" && i + 1 < argc) {
            adhoc_oracle_trace = argv[++i];
        }
        else if (arg == "--adhoc-oracle-patch" && i + 1 < argc) {
            adhoc_oracle_patch = argv[++i];
        }
        else if (arg == "--adhoc-trace-json" && i + 1 < argc) {
            adhoc_trace_json = argv[++i];
        }
        else if (arg == "--adhoc-vm" && i + 1 < argc) {
            const auto parsed = gt::adhoc::parse_adhoc_vm_mode(argv[++i]);
            if (!parsed) {
                std::cerr << "--adhoc-vm must be gtts|readable|recompiled\n";
                return 2;
            }
            adhoc_vm_mode = *parsed;
        }
        else {
            std::cerr << "gt_headless: unknown argument \"" << arg << "\"\n";
            return 2;
        }
    }
    if (g_ge_backend_name != "exact" && g_ge_backend_name != "gpu") {
        std::cerr << "--ge-backend must be exact or gpu\n";
        return 2;
    }
    if (g_ge_backend_name == "gpu") {
        std::cerr << "gt_headless has no GPU present backend; use gt_play\n";
        return 2;
    }
    std::filesystem::create_directories(std::filesystem::path(log_path).parent_path());
    std::filesystem::create_directories(std::filesystem::path(g_dump_dir));
    g_log.open(log_path, std::ios::out | std::ios::trunc);
    try {
        if (!launch.car_portrait.empty()) throw std::runtime_error("--car-portrait needs gt_play or gt_native");
        std::string mount_error;
        if (!gt::app::mount_game(launch, "work/recomp/memstick", &mount_error)) {
            std::cerr << mount_error << "\n";
            return 2;
        }
    } catch (const std::exception &ex) {
        log_line(std::string("[vfs] mount failed: ") + ex.what());
        std::cerr << "vfs mount failed: " << ex.what() << "\n";
        return 1;
    }
    g_path_log.open("work/recomp/logs/io_paths.log", std::ios::out | std::ios::trunc);

    try {
        auto elf = psprecomp::Elf32Image::from_file(elf_path);
        Runtime rt{ram_size};
        rt.set_game_root(game_root);
        const auto stats = elf.load_and_relocate(rt.memory(), psprecomp::kDefaultPspUserLoadBase);
        log_line("[boot] loaded " + elf_path.string() + " relocations=" + std::to_string(stats.total) +
                 " ram=" + std::to_string(ram_size >> 20) + "M");

        gt::GuestView view{};
        view.ram = const_cast<std::uint8_t *>(rt.memory().bytes().data());
        view.ram_size = static_cast<std::uint32_t>(rt.memory().bytes().size());
        view.vram = const_cast<std::uint8_t *>(rt.memory().vram_bytes().data());
        view.vram_size = rt.memory().vram_size();
        auto ge_engine = std::make_unique<gt::ge::GeEngine>(view);
        auto soft = std::make_unique<gt::ge::SoftRaster>(view);
        soft->set_max_threads(ge_threads);
        ge_engine->set_backend(soft.get());
        g_ge_engine = ge_engine.get();
        std::unique_ptr<gt::ge::GeRecorder> recorder;  // control command gerec
        using gt::ge::RecordOp;
        const auto recorded = [&recorder](RecordOp op, std::initializer_list<std::uint32_t> args, auto &&call) -> int {
            if (!recorder) return call();
            recorder->before();
            const int rc = call();
            if (!recorder->after(op, args, rc)) recorder.reset();
            return rc;
        };
        const auto word = [](int v) { return static_cast<std::uint32_t>(v); };
        g_ge_ops.enqueue = [&](std::uint32_t list, std::uint32_t stall, int cbid, std::uint32_t arg, bool head) {
            return recorded(RecordOp::Enqueue, {list, stall, word(cbid), arg, head ? 1u : 0u},
                            [&] { return ge_engine->enqueue(list, stall, cbid, arg, head); });
        };
        g_ge_ops.list_sync = [&](int id, int mode) {
            return recorded(RecordOp::ListSync, {word(id), word(mode)}, [&] { return ge_engine->list_sync(id, mode); });
        };
        g_ge_ops.draw_sync = [&](int mode) {
            return recorded(RecordOp::DrawSync, {word(mode)}, [&] { return ge_engine->draw_sync(mode); });
        };
        g_ge_ops.run = [&] {
            recorded(RecordOp::Run, {}, [&] { ge_engine->run(); return 0; });
        };
        ge_engine->on_callback = [engine = ge_engine.get()](int cbid, int kind, std::uint32_t arg) {
            g_ge_pending_callbacks.push_back(PendingGeCallback{cbid, kind, arg, engine->callback_end_addr()});
        };

        for (const auto &e : kGtImportNames)
            g_import_name_map[std::string(e.lib) + "|" + hex32(e.nid)] = e.name;
        if (!g_trace_path.empty()) {
            const char *seg = g_trace_stop_after_first_reads ? "boot_to_first_reads" : "boot_to_first_ge";
            g_trace = std::make_unique<gt::trace::Writer>(g_trace_path, "gt-runtime", "m2", seg);
            g_trace->set_stack_mask_provider([] { return gt::core::g_thread_stack_ranges; });
            g_trace->set_guest_memory(rt.memory().bytes().data(), 0x08000000u, rt.memory().bytes().size());
            log_line("[trace] writing " + g_trace_path);
        }
        psprecomp::register_generated_functions(rt);
        // A unit that does not fit the others: the runtime then finds every function by address. Its table of
        // units charges guest time differently, and the recorded scenarios are timed without it.
        rt.register_generated_unit(0u, 0x0910E000u, 0x10000u, [](Runtime &, AllegrexContext &) {}, nullptr);
        log_line("[boot] registered generated functions=" + std::to_string(rt.function_count()));
        if (adhoc_vm_mode != gt::adhoc::AdhocVmMode::Recompiled) {
            std::string redirect_error;
            if (!gt::adhoc::install_runtime_redirects(rt, adhoc_vm_mode, &redirect_error)) {
                log_line("[adhoc-vm] redirect install failed: " + redirect_error);
                std::cerr << "adhoc-vm redirect install failed: " << redirect_error << "\n";
                return 2;
            }
            if (!redirect_error.empty()) log_line("[adhoc-vm] " + redirect_error);
            log_line(std::string("[adhoc-vm] redirects installed mode=") + gt::adhoc::adhoc_vm_mode_name(adhoc_vm_mode));
        }

        auto module = elf.find_module_info(rt.memory(), psprecomp::kDefaultPspUserLoadBase);
        if (!module) throw psprecomp::Error("module info not found");

        // Register a generic stub for every imported NID first, then override the ones we implement.
        // (run() calls stop() on a missing HLE import, so no import may be left unregistered.)
        auto reg = [&rt](std::string lib, std::uint32_t nid,
                         std::function<void(Runtime &, AllegrexContext &)> fn) {
            if (!g_trace) {
                rt.register_hle(lib, nid, std::move(fn));
                return;
            }
            std::string name = import_display_name(lib, nid);
            rt.register_hle(lib, nid,
                [lib, nid, name, fn = std::move(fn)](Runtime &r, AllegrexContext &ctx) {
                    const std::uint32_t a[4] = {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]};
                    const std::int32_t tid = g_threads.current_uid;
                    const std::string tname = current_thread_name();
                    const auto token = psprecomp::capture_runtime_execution_context();
                    fn(r, ctx);
                    std::optional<std::uint32_t> ret;
                    if (psprecomp::runtime_execution_context_matches(token)) ret = ctx.gpr[2];
                    if (g_trace) {
                        g_trace->call(lib, nid, name, a, ret, tid, tname, virtual_time_us());
                        if (name == "sceGeListEnQueue" && !g_trace_first_ge) {
                            g_trace_first_ge = true;
                            g_trace->state("first_ge", r.cpu().pc, virtual_time_us(), tid, tname);
                        }
                        if (g_trace_max_calls != 0u && g_trace->calls() >= g_trace_max_calls)
                            r.stop("trace call limit reached");
                    }
                });
        };
        const auto imports = elf.scan_imports(rt.memory(), *module);
        for (const auto &imp : imports) {
            std::string key = imp.library + "::" + hex32(imp.nid);
            reg(imp.library, imp.nid,
                [key](Runtime &, AllegrexContext &ctx) {
                    if (g_seen_unimplemented.insert(key).second)
                        log_line("[unimplemented] " + key + " a0=" + hex32(ctx.gpr[4]) +
                                 " a1=" + hex32(ctx.gpr[5]) + " a2=" + hex32(ctx.gpr[6]) +
                                 " a3=" + hex32(ctx.gpr[7]));
                    ctx.set_gpr(2, 0u);
                });
        }
        log_line("[boot] imports registered=" + std::to_string(imports.size()));

        // User arena begins after the ELF image.
        std::uint64_t image_end = 0;
        for (std::size_t i = 0; i < elf.segments().size(); ++i) {
            const auto &seg = elf.segments()[i];
            if (seg.type != 1u) continue;
            image_end = std::max<std::uint64_t>(image_end,
                elf.segment_runtime_address(i, psprecomp::kDefaultPspUserLoadBase) + seg.memory_size);
        }
        user_mem_init(0x08800000u, 0x0A000000u, 0x08000000u + static_cast<std::uint32_t>(rt.memory().ram_view().size()));
        const std::uint32_t elf_end = align_up_pow2(static_cast<std::uint32_t>(image_end), 16u);
        user_mem_reserve(0x08804000u, elf_end);
        log_line("[boot] elf_end=" + hex32(elf_end) + " gp=" + hex32(module->gp));

        // Boot kernel objects come from the single UID pool: idle0, idle1, module, root.
        g_idle0_uid = alloc_kernel_uid();
        g_idle1_uid = alloc_kernel_uid();
        g_module_uid = alloc_kernel_uid();
        g_root_thread_uid = alloc_kernel_uid();

        // Root/module_start thread: 0x400-byte stack from the top of userMemory.
        ThreadRecord main_thread{};
        main_thread.name = "root";
        main_thread.priority = 0x20u;
        main_thread.stack_size = 0x400u;
        main_thread.stack_bottom = user_mem_alloc(0x400u, true, 16u, 16u);
        main_thread.stack_top = main_thread.stack_bottom + 0x400u;
        main_thread.kernel_context = main_thread.stack_top - 0x100u;
        main_thread.state = ThreadState::Running;
        if (!rt.memory().contains(main_thread.stack_bottom, 0x400u))
            throw psprecomp::Error("root stack outside user RAM");
        std::memset(rt.memory().raw_pointer(main_thread.stack_bottom, 0x300u), 0xFF, 0x300u);
        rt.memory().zero(main_thread.kernel_context, 0x100u);
        rt.memory().store32(main_thread.stack_bottom, g_root_thread_uid);
        rt.memory().store32(main_thread.kernel_context + 0xC0u, g_root_thread_uid);
        rt.memory().store32(main_thread.kernel_context + 0xC8u, main_thread.stack_bottom);
        rt.memory().store32(main_thread.kernel_context + 0xF8u, 0xFFFFFFFFu);
        rt.memory().store32(main_thread.kernel_context + 0xFCu, 0xFFFFFFFFu);
        g_threads.current_uid = static_cast<std::int32_t>(g_root_thread_uid);
        g_threads.threads.emplace(static_cast<std::int32_t>(g_root_thread_uid), main_thread);

        rt.register_function(0x00000000u, &psp_thread_return, "psp_thread_return");
        rt.register_function(0x00000004u, &gt_callback_return, "psp_callback_return");
        // Two made-up monitors, so the menu has a list without a screen.
        static gt::pc::SettingsHost pc_host(launch.settings, {{"Display 1", 1080}, {"Display 2", 1440}});
        if (!launch.builtin_dir.empty() || !launch.settings.empty() || launch.mods_active()) {
            pc_host.spare_memory = ram_size > 32u * 1024u * 1024u;
            pc_host.gpu = launch.ge_backend.empty() ? pc_host.settings().enhanced : launch.ge_backend == "gpu";
            std::function<float()> fog_scale;
            if (pc_host.gpu) fog_scale = [] { return pc_host.fog_scale(); };
            gt::pc::install_pc_natives(rt, pc_host, fog_scale, gt::adhoc::installed_raw_prologue());
        }
        rt.register_function(kHleTrampolinePc, &gt_hle_deferred_trampoline, "hle_deferred_trampoline");

        gt::hle::register_all(rt);
        // starvation hook: clock + preemption
        psprecomp::set_runtime_starvation_hook(&scheduler_starvation_hook, 2048u);
        psprecomp::set_runtime_post_dispatch_hook(&post_dispatch_hook);

        // GE presentation/flush and frame dumps once per guest vblank.
        std::vector<bool> dumped(dump_frames.size(), false);
        std::vector<bool> stated(state_at.size(), false);
        g_pacer_present_hook = [&]() {
            recorded(RecordOp::Vblank,
                     {g_display_fb_top, g_display_fb_stride, ge_engine->context().cmd[0xD2] & 3u}, [&] {
                         ge_engine->next_frame();
                         ge_engine->flush();
                         return 0;
                     });
            const std::uint64_t now_us = virtual_time_us();
            if ((g_pacer_vblanks % 600u) == 0u)
                log_line("[progress] vblanks=" + std::to_string(g_pacer_vblanks) + " us=" + std::to_string(now_us));
            if (!g_display_fb_valid) return;
            const auto fmt = static_cast<gt::ge::PixelFormat>(ge_engine->context().cmd[0xD2] & 3u);
#if GT_HAVE_ROUTE_TRACE
            if (!adhoc_trace_json.empty())
                gt::adhoc::gt_adhoc_route_frame(rt, rt.cpu(), static_cast<std::uint32_t>(g_pacer_vblanks));
#endif
            const bool auto_movie_done =
                gt::hle::g_movie_title_ready || gt::hle::g_movie_eos || gt::hle::g_movie_finished;
            if (g_trace && ((auto_movie_done && !g_auto_title_done) ||
                            (g_auto_title_done && !g_auto_menu_done))) {
                soft->present(g_display_fb_top, g_display_fb_stride, fmt);
                std::uint32_t aw = 0, ah = 0;
                const std::uint32_t *apx = soft->present_pixels(&aw, &ah);
                if (apx != nullptr) {
                    std::size_t nonblack = 0;
                    for (std::uint32_t i = 0; i < aw * ah; ++i)
                        if ((apx[i] & 0x00FFFFFFu) != 0u) ++nonblack;
                    if (!g_auto_title_done) {
                        if (auto_movie_done && nonblack > 0u) {
                            g_trace->state("title", rt.cpu().pc, now_us, g_threads.current_uid,
                                           current_thread_name());
                            log_line("[dump] trace state title at " + std::to_string(now_us) + " us");
                            g_auto_title_done = true;
                        }
                    } else if (!g_auto_menu_done) {
                        if (nonblack >= 84000u) {
                            if (++g_auto_menu_streak >= 2) {
                                g_trace->state("menu", rt.cpu().pc, now_us, g_threads.current_uid,
                                               current_thread_name());
                                log_line("[dump] trace state menu at " + std::to_string(now_us) + " us");
                                g_auto_menu_done = true;
                            }
                        } else {
                            g_auto_menu_streak = 0;
                        }
                    }
                }
            }
            const auto write_frame = [&](const std::string &path) {
                soft->present(g_display_fb_top, g_display_fb_stride, fmt);
                std::uint32_t w = 0, h = 0;
                const std::uint32_t *px = soft->present_pixels(&w, &h);
                return px != nullptr && gt::ge::write_png_rgb(path, px, w, h);
            };
#ifdef __linux__
            if (control) {
                control->shot = write_frame;
                control->render = [&](bool on) { ge_engine->set_drawing(on); };
                control->record_ge = [&](const std::string &path, std::uint32_t frames) {
                    recorder = std::make_unique<gt::ge::GeRecorder>(view, *ge_engine, path, frames);
                };
                control->after_fork = [&] { soft->after_fork(); };
                control->serve(rt);
            }
#endif
            for (std::size_t i = 0; i < dump_frames.size(); ++i) {
                if (dumped[i] || now_us < dump_frames[i].first) continue;
                if (write_frame(dump_frames[i].second)) {
                    log_line("[dump] wrote " + dump_frames[i].second + " at " + std::to_string(now_us) + " us");
                    dumped[i] = true;
                }
            }
            for (std::size_t i = 0; i < state_at.size(); ++i) {
                if (stated[i] || now_us < state_at[i].first) continue;
                if (g_trace) g_trace->state(state_at[i].second, ge_engine->context().vertex_addr, now_us,
                                            g_threads.current_uid, current_thread_name());
                stated[i] = true;
            }
            if (stop_at_us != 0 && now_us >= stop_at_us) {
                // emit any remaining requested checkpoints that are due
                for (std::size_t i = 0; i < state_at.size(); ++i) {
                    if (!stated[i] && now_us >= state_at[i].first) {
                        if (g_trace) g_trace->state(state_at[i].second, ge_engine->context().vertex_addr, now_us,
                                                    g_threads.current_uid, current_thread_name());
                        stated[i] = true;
                    }
                }
                log_line("[stop] reached virtual stop at " + std::to_string(now_us) + " us");
                rt.stop("virtual stop reached at " + std::to_string(now_us) + " us");
            }
        };
        g_wall_start = std::chrono::steady_clock::now();
        if (no_pace) g_wall_pacing_enabled = false;
        else enable_wall_clock_pacing();

        // PSP loader invokes module_start(argc/len, argp) with a 33-byte
        // command-line string block ending in NUL (PPSSPP: len=33,
        // argp=0x09fffed0; disc0:/PSP_GAME/SYSDIR/EBOOT.BIN is 32 chars + NUL).
        const std::string module_arg_string = "disc0:/PSP_GAME/SYSDIR/EBOOT.BIN";
        const std::uint32_t module_argp = 0x09FFFED0u;
        if (!rt.memory().contains(module_argp, module_arg_string.size() + 1u))
            throw psprecomp::Error("module_start argument block outside user RAM");
        rt.memory().copy_in(module_argp,
            std::span<const std::uint8_t>(reinterpret_cast<const std::uint8_t *>(module_arg_string.data()),
                                          module_arg_string.size() + 1u));
        rt.cpu().set_gpr(28, module->gp);
        rt.cpu().set_gpr(26, main_thread.kernel_context);
        rt.cpu().set_gpr(29, main_thread.stack_top - 0x170u);
        rt.cpu().set_gpr(30, main_thread.stack_top - 0x170u);
        rt.cpu().set_gpr(31, 0u);
        rt.cpu().set_gpr(4, static_cast<std::uint32_t>(module_arg_string.size() + 1u));
        rt.cpu().set_gpr(5, module_argp);

        if (!adhoc_oracle_fixture.empty()) {
#if __has_include("adhoc/recompiled_oracle.hpp")
            // Run guest .ctors (guest base + 0x477d34, 0x538 bytes) on the root
            // thread context before the isolated oracle; skip only sentinel slots.
            const std::uint32_t ctor_table = psprecomp::kDefaultPspUserLoadBase + 0x477d34u;
            const std::uint32_t ctor_bytes = 0x538u;
            int ctor_ok = 0, ctor_fail = 0;
            if (rt.memory().contains(ctor_table, ctor_bytes)) {
                AllegrexContext cctx = rt.cpu();
                for (std::uint32_t off = 0; off < ctor_bytes; off += 4u) {
                    const std::uint32_t fn = rt.memory().load32(ctor_table + off);
                    if (fn == 0u || fn == 0xFFFFFFFFu) continue;
                    cctx.pc = 0u;
                    cctx.gpr[31] = 0u;
                    if (gt::core::run_guest_call(rt, cctx, fn, 0u, 0u, 0u)) {
                        ++ctor_ok;
                    } else {
                        ++ctor_fail;
                        log_line("[oracle] ctor failed off=" + std::to_string(off) + " fn=" + hex32(fn) +
                                 " pc=" + hex32(cctx.pc) + " stop=" + rt.stop_reason());
                        break;
                    }
                }
            } else {
                log_line("[oracle] .ctors table outside RAM");
            }
            log_line("[oracle] ctors ok=" + std::to_string(ctor_ok) + " fail=" + std::to_string(ctor_fail));
            AllegrexContext octx = rt.cpu();
            octx.pc = 0u;
            octx.gpr[31] = 0u;
            const std::string oracle_module = adhoc_oracle_module.empty() ? elf_path.string() : adhoc_oracle_module;
            const int rc = gt::adhoc::gt_adhoc_oracle_run(rt, octx, adhoc_oracle_fixture,
                                                          oracle_module, adhoc_oracle_entry,
                                                          adhoc_oracle_trace, adhoc_oracle_patch);
            log_line("[oracle] returned " + std::to_string(rc));
            return rc;
#else
            std::cerr << "oracle support not built (runtime/adhoc/recompiled_oracle.cpp missing)\n";
            return 2;
#endif
        }
        const std::uint32_t entry = elf.runtime_entry(psprecomp::kDefaultPspUserLoadBase);
        log_line("[boot] running from entry " + hex32(entry));
        bool route_trace_active = false;
        auto route_finish = [&]() {
#if GT_HAVE_ROUTE_TRACE
            if (route_trace_active) {
                gt::adhoc::gt_adhoc_route_finish(rt, rt.cpu(), static_cast<std::uint32_t>(g_pacer_vblanks));
                route_trace_active = false;
            }
#endif
        };
#if GT_HAVE_ROUTE_TRACE
        if (!adhoc_trace_json.empty()) {
            const int route_rc = gt::adhoc::gt_adhoc_route_configure(
                rt, rt.cpu(), gt::adhoc::adhoc_vm_mode_name(adhoc_vm_mode), adhoc_trace_json.c_str());
            if (route_rc != 0) {
                log_line("[adhoc-trace] configure failed rc=" + std::to_string(route_rc));
                std::cerr << "adhoc trace configure failed\n";
                return 2;
            }
            route_trace_active = true;
            log_line("[adhoc-trace] writing " + adhoc_trace_json);
        }
#endif
#ifdef GT_CAPTURE
        if (gt_capture_install(&rt, gt::adhoc::installed_raw_prologue(), psprecomp::kDefaultPspUserLoadBase, elf_end)) {
            log_line("[capture] r9 entry-context probe installed");
            if (route_trace_active) log_line("[capture] warning: probe replaced the --adhoc-trace-json route hook");
        }
#endif
        if (g_trace) g_trace->state("entry", entry, virtual_time_us(), g_threads.current_uid, "module_start");
        try {
            rt.run(entry, max_dispatches);
            route_finish();
            // The guest did something the CPU model cannot run: report it like any other fault.
            const std::string &why = rt.stop_reason();
            if (why.starts_with("Unsupported Allegrex") || why.starts_with("No recompiled function")) {
                std::string regs;
                for (int i = 0; i < 32; ++i) regs += " r" + std::to_string(i) + "=" + hex32(rt.cpu().gpr[i]);
                throw std::runtime_error(why + regs);
            }
        } catch (const std::exception &ex) {
            route_finish();
            if (const char *path = std::getenv("GT_DUMP_RAM_ON_ERROR"); path != nullptr && *path != '\0') {
                std::ofstream out(path, std::ios::binary | std::ios::trunc);
                const auto &bytes = rt.memory().bytes();
                out.write(reinterpret_cast<const char *>(bytes.data()),
                          static_cast<std::streamsize>(bytes.size()));
                std::cerr << "dumped guest RAM to " << path << " (" << bytes.size() << " bytes)\n";
            }
            if (const char *path = std::getenv("GT_DUMP_CALLS_ON_ERROR"); path != nullptr && *path != '\0') {
                std::ofstream out(path, std::ios::out | std::ios::trunc);
                const std::uint64_t n = g_recent_hle_next;
                const std::uint64_t first = n > 2048u ? n - 2048u : 0u;
                for (std::uint64_t i = first; i < n; ++i) {
                    const RecentHleCall &c = g_recent_hle[i % 2048u];
                    out << c.t_us << ' ' << c.tid << ' ' << c.name << ' ' << hex32(c.nid) << ' '
                        << hex32(c.args[0]) << ' ' << hex32(c.args[1]) << ' ' << hex32(c.args[2])
                        << ' ' << hex32(c.args[3]) << ' ' << (c.has_ret ? hex32(c.ret) : "-");
                    out << '\n';
                }
                std::cerr << "dumped recent HLE calls to " << path << " (" << (n - first) << ")\n";
            }
            throw;
        }
        rt.report_hle_histogram(40);
        if (g_mod_data_flush) g_mod_data_flush();
        log_line("[boot] stopped: " + rt.stop_reason());
        std::cout << "stop_reason: " << rt.stop_reason() << "\n";
        return g_first_ge_seen ? 0 : 2;
    } catch (const std::exception &ex) {
        log_line(std::string("[error] ") + ex.what());
        std::cerr << "gt_headless error: " << ex.what() << "\n";
        return 1;
    }
}
