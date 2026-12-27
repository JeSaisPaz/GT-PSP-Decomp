// GT windowed app: recompiled EBOOT + runtime HLE + GE processor + SDL3/Vulkan
// presenter. Default GE backend is the exact software rasterizer; --ge-backend
// gpu selects the Vulkan GeBackend.
#include "core/core.hpp"
#include "hle/hle.hpp"
#include "ge/ge.hpp"
#include "ge/softraster/softraster.hpp"
#include "tools/ge/softraster.hpp"
#include "platform/audio.hpp"
#include "platform/backend.hpp"
#include "platform/input.hpp"
#include "platform/window.hpp"
#include "adhoc/gtts_redirect.hpp"
#if __has_include("adhoc/route_trace.hpp") && __has_include("adhoc/route_trace.cpp")
#include "adhoc/route_trace.hpp"
#define GT_HAVE_ROUTE_TRACE 1
#endif
#include "app/car_portrait.hpp"
#include "app/launch_options.hpp"
#include "mod/menu_mouse.hpp"
#include "mod/pc_natives_recompiled.hpp"

#include <SDL3/SDL.h>

using namespace gt::core;

int main(int argc, char **argv) {
    std::uint64_t max_dispatches = std::numeric_limits<std::uint64_t>::max();
    bool integer_scale = false;
    bool no_audio = false;
    bool no_pace = false;
    std::uint64_t stop_at_us = 0;
    std::vector<std::pair<std::uint64_t, std::string>> dump_frames;
    std::vector<std::pair<std::uint64_t, std::string>> state_at;
    std::string adhoc_trace_json;
    gt::adhoc::AdhocVmMode adhoc_vm_mode = gt::adhoc::AdhocVmMode::Recompiled;
    gt::app::LaunchOptions launch;
    launch.log = "work/recomp/logs/play.log";
    if (const char *backend_env = std::getenv("GT_GE_BACKEND"); backend_env != nullptr && *backend_env != '\0')
        g_ge_backend_name = backend_env;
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
    std::uint32_t internal_scale = launch.scale;
    argc = static_cast<int>(host_argv.size());
    argv = host_argv.data();
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg = argv[i];
        if (arg == "--max-dispatches" && i + 1 < argc) max_dispatches = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--max-seconds" && i + 1 < argc) g_wall_limit = std::strtod(argv[++i], nullptr);
        else if (arg == "--dump-dir" && i + 1 < argc) g_dump_dir = argv[++i];
        else if (arg == "--integer-scale") integer_scale = true;
        else if (arg == "--no-audio") no_audio = true;
        else if (arg == "--no-pace") no_pace = true;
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
        else if (arg == "--adhoc-trace-json" && i + 1 < argc) adhoc_trace_json = argv[++i];
        else if (arg == "--trace" && i + 1 < argc) g_trace_path = argv[++i];
        else if (arg == "--trace-max-calls" && i + 1 < argc) g_trace_max_calls = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--trace-first-reads") g_trace_stop_after_first_reads = true;
        else if (arg == "--adhoc-vm" && i + 1 < argc) {
            const auto parsed = gt::adhoc::parse_adhoc_vm_mode(argv[++i]);
            if (!parsed) {
                std::cerr << "--adhoc-vm must be gtts|readable|recompiled\n";
                return 2;
            }
            adhoc_vm_mode = *parsed;
        }
        else {
            std::cerr << "gt_play: unknown argument \"" << arg << "\"\n";
            return 2;
        }
    }
    if (g_ge_backend_name != "exact" && g_ge_backend_name != "gpu") {
        std::cerr << "--ge-backend must be exact or gpu\n";
        return 2;
    }
    // Without --ge-backend the settings file chooses.
    if (!launch.settings.empty() && launch.ge_backend.empty()) {
        std::string error;
        const auto settings = gt::pc::load_pc_settings(launch.settings, &error);
        if (settings && settings->enhanced) g_ge_backend_name = "gpu";
    }
    g_stop_on_first_ge = false;
    std::filesystem::create_directories(std::filesystem::path(log_path).parent_path());
    std::filesystem::create_directories(std::filesystem::path(g_dump_dir));
    g_log.open(log_path, std::ios::out | std::ios::trunc);
    try {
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

    if (!SDL_InitSubSystem(SDL_INIT_EVENTS)) {
        std::cerr << "SDL_InitSubSystem failed: " << SDL_GetError() << "\n";
        return 1;
    }
    const bool portrait_run = !launch.car_portrait.empty(); // no window, no sound, as fast as it goes
    gt::platform::Window window;
    gt::platform::WindowOptions win_opts;
    win_opts.internal_scale = internal_scale;
    win_opts.integer_scale = integer_scale;
    win_opts.resizable = true;
    win_opts.fullscreen = launch.fullscreen;
    if (!portrait_run && !window.create("Gran Turismo", win_opts)) {
        std::cerr << "window create failed: " << SDL_GetError() << "\n";
        return 1;
    }
    gt::pc::SettingsHost pc_host(launch.settings, gt::platform::displays());
    pc_host.gpu = g_ge_backend_name == "gpu";
    if (!launch.settings.empty() && !portrait_run) {
        if (!launch.scale_given && pc_host.gpu) internal_scale = gt::pc::render_scale(pc_host.picture_height());
        if (!launch.fullscreen) window.apply(pc_host.settings());
    }
    gt::platform::SdlGeBackend host;
    gt::platform::BackendOptions backend_opts;
    backend_opts.internal_scale = internal_scale;
    if (!portrait_run && !host.init(&window, backend_opts)) {
        std::cerr << "Vulkan backend init failed\n";
        return 1;
    }
    if (!gt::input_load_controls(launch.controls.string())) gt::input_use_default_controls();
    gt::core::g_key_hook = gt::input_free_key;
    gt::core::g_rumble_hook = gt::input_rumble;
    pc_host.input = gt::platform::input_hooks();
    gt::platform::use_input_settings(pc_host.settings());
    std::string stop_reason;
    try {
        auto elf = psprecomp::Elf32Image::from_file(elf_path);
        Runtime rt;
        rt.set_game_root(game_root);
        const auto stats = elf.load_and_relocate(rt.memory(), psprecomp::kDefaultPspUserLoadBase);
        log_line("[boot] loaded " + elf_path.string() + " relocations=" + std::to_string(stats.total));
        for (const auto &e : kGtImportNames)
            g_import_name_map[std::string(e.lib) + "|" + hex32(e.nid)] = e.name;
        if (!g_trace_path.empty()) {
            const char *seg = g_trace_stop_after_first_reads ? "boot_to_first_reads" : "boot_to_title";
            g_trace = std::make_unique<gt::trace::Writer>(g_trace_path, "gt-runtime", "m2", seg);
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
                host.shutdown();
                window.destroy();
                return 2;
            }
            if (!redirect_error.empty()) log_line("[adhoc-vm] " + redirect_error);
            log_line(std::string("[adhoc-vm] redirects installed mode=") + gt::adhoc::adhoc_vm_mode_name(adhoc_vm_mode));
        }

        // GE processor + selected backend.
        gt::GuestView view{};
        view.ram = const_cast<std::uint8_t *>(rt.memory().bytes().data());
        view.ram_size = static_cast<std::uint32_t>(rt.memory().bytes().size());
        view.vram = const_cast<std::uint8_t *>(rt.memory().vram_bytes().data());
        view.vram_size = rt.memory().vram_size();
        gt::ge::GeEngine engine(view);
        std::unique_ptr<gt::ge::SoftRaster> soft;
        std::unique_ptr<gt::app::CarPortrait> portrait;
        if (portrait_run) {
            portrait = std::make_unique<gt::app::CarPortrait>(view, launch.car_portrait);
            engine.set_backend(portrait.get());
            log_line(std::string("[portrait] drawn by ") + portrait->device());
        } else if (g_ge_backend_name == "gpu") {
            engine.set_backend(&host);
        } else {
            soft = std::make_unique<gt::ge::SoftRaster>(view);
            engine.set_backend(soft.get());
        }
        g_ge_engine = &engine;
        g_ge_ops.enqueue = [&engine](std::uint32_t list, std::uint32_t stall, int cbid,
                                     std::uint32_t arg, bool head) {
            return engine.enqueue(list, stall, cbid, arg, head);
        };
        g_ge_ops.list_sync = [&engine](int id, int mode) { return engine.list_sync(id, mode); };
        g_ge_ops.draw_sync = [&engine](int mode) { return engine.draw_sync(mode); };
        g_ge_ops.run = [&engine]() { engine.run(); };
        engine.on_callback = [&engine](int cbid, int kind, std::uint32_t arg) {
            g_ge_pending_callbacks.push_back(PendingGeCallback{cbid, kind, arg, engine.callback_end_addr()});
        };
        gt::AudioOutput audio;
        if (!no_audio && !portrait) {
            if (audio.open())
                g_audio_output_hook = [&audio](const std::int16_t *samples, std::uint32_t frames) { audio.push(samples, frames); };
            else
                log_line(std::string("[audio] no sound: ") + SDL_GetError());
        }
        if (!portrait) g_display_target_hook = [&host](std::uint32_t top) { host.set_display_target(top); };
        if (!portrait) g_pacer_skip_hook = [&host](bool skip) {
            host.set_display_target(g_display_fb_top);
            host.set_skip_display_frame(skip);
        };
        std::vector<bool> dumped(dump_frames.size(), false);
        std::vector<bool> stated(state_at.size(), false);
        g_pacer_present_hook = [&]() {
            if (portrait) {
                engine.next_frame();
                engine.flush();
                if (!g_display_fb_valid) return;
                const auto end = portrait->displayed(
                    g_display_fb_top, static_cast<gt::ge::PixelFormat>(engine.context().cmd[0xD2] & 3u), virtual_time_us());
                if (!end.empty()) rt.stop(end);
                return;
            }
            window.pump_events();
            if (window.quit_requested()) {
                rt.stop("window closed");
                return;
            }
            if (pc_host.take_screen_change()) window.apply(pc_host.settings());
            if (pc_host.take_input_change()) gt::platform::use_input_settings(pc_host.settings());
            const gt::CtrlState input = gt::poll();
            g_ctrl_buttons = input.buttons | gt::pc::g_menu_mouse.frame(input.buttons != 0 || input.lx != 128 || input.ly != 128);
            g_ctrl_lx = input.lx;
            g_ctrl_ly = input.ly;
            g_ctrl_accel = input.accel;
            g_ctrl_brake = input.brake;
            engine.next_frame();
            engine.flush();
            const std::uint64_t now_us = virtual_time_us();
#if GT_HAVE_ROUTE_TRACE
            if (!adhoc_trace_json.empty())
                gt::adhoc::gt_adhoc_route_frame(rt, rt.cpu(), static_cast<std::uint32_t>(g_pacer_vblanks));
#endif
            if (g_trace) {
                for (std::size_t i = 0; i < state_at.size(); ++i) {
                    if (!stated[i] && now_us >= state_at[i].first) {
                        g_trace->state(state_at[i].second, rt.cpu().pc, now_us, g_threads.current_uid,
                                       current_thread_name());
                        stated[i] = true;
                    }
                }
            }
            std::uint32_t present_w = 0, present_h = 0;
            const std::uint32_t *present_px = nullptr;
            bool present_ready = false;
            if (g_display_fb_valid) {
                present_ready = true;
                const auto fmt = static_cast<gt::ge::PixelFormat>(engine.context().cmd[0xD2] & 3u);
                if (soft) {
                    soft->present(g_display_fb_top, g_display_fb_stride, fmt);
                    present_px = soft->present_pixels(&present_w, &present_h);
                    if (!g_pacer_skip_display && present_px != nullptr)
                        host.present_softraster(present_px, present_w, present_h);
                } else {
                    host.set_display_target(g_display_fb_top);
                    host.present(g_display_fb_top, g_display_fb_stride, fmt);
                }
            }
            for (std::size_t i = 0; i < dump_frames.size(); ++i) {
                if (dumped[i] || now_us < dump_frames[i].first) continue;
                if (!present_ready) continue;
                if (soft) {
                    if (present_px != nullptr && gt::ge::write_png_rgb(dump_frames[i].second, present_px,
                                                                      present_w, present_h)) {
                        log_line("[dump] wrote " + dump_frames[i].second + " at " + std::to_string(now_us) + " us");
                        dumped[i] = true;
                    }
                } else {
                    std::vector<std::uint8_t> rgba;
                    std::uint32_t rw = 0, rh = 0;
                    if (host.read_target(g_display_fb_top, rgba, rw, rh) && rw != 0 && rh != 0) {
                        std::vector<std::uint32_t> px(static_cast<std::size_t>(rw) * rh);
                        for (std::size_t k = 0; k < px.size(); ++k)
                            px[k] = static_cast<std::uint32_t>(rgba[k * 4 + 0]) |
                                    (static_cast<std::uint32_t>(rgba[k * 4 + 1]) << 8) |
                                    (static_cast<std::uint32_t>(rgba[k * 4 + 2]) << 16) |
                                    (static_cast<std::uint32_t>(rgba[k * 4 + 3]) << 24);
                        if (gt::ge::write_png_rgb(dump_frames[i].second, px.data(), rw, rh)) {
                            log_line("[dump] wrote " + dump_frames[i].second + " at " + std::to_string(now_us) + " us");
                            dumped[i] = true;
                        }
                    }
                }
            }
            if (stop_at_us != 0 && now_us >= stop_at_us) {
                log_line("[stop] reached virtual stop at " + std::to_string(now_us) + " us");
                rt.stop("virtual stop reached at " + std::to_string(now_us) + " us");
            }
        };

        auto module = elf.find_module_info(rt.memory(), psprecomp::kDefaultPspUserLoadBase);
        if (!module) throw psprecomp::Error("module info not found");

        // Generic stubs for every imported NID; implemented HLE overrides these.
        const auto imports = elf.scan_imports(rt.memory(), *module);
        for (const auto &imp : imports) {
            std::string key = imp.library + "::" + hex32(imp.nid);
            rt.register_hle(imp.library, imp.nid, [key](Runtime &, AllegrexContext &ctx) {
                if (g_seen_unimplemented.insert(key).second)
                    log_line("[unimplemented] " + key + " a0=" + hex32(ctx.gpr[4]) +
                             " a1=" + hex32(ctx.gpr[5]) + " a2=" + hex32(ctx.gpr[6]) +
                             " a3=" + hex32(ctx.gpr[7]));
                ctx.set_gpr(2, 0u);
            });
        }
        log_line("[boot] imports registered=" + std::to_string(imports.size()));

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
        g_idle0_uid = alloc_kernel_uid();
        g_idle1_uid = alloc_kernel_uid();
        g_module_uid = alloc_kernel_uid();
        g_root_thread_uid = alloc_kernel_uid();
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
        if (!launch.builtin_dir.empty() || !launch.settings.empty() || launch.mods_active()) {
            gt::pc::install_pc_natives(rt, pc_host, [&pc_host] { return pc_host.fog_scale(); }, gt::adhoc::installed_raw_prologue());
        }
        rt.register_function(kHleTrampolinePc, &gt_hle_deferred_trampoline, "hle_deferred_trampoline");
        gt::hle::register_all(rt);
        psprecomp::set_runtime_starvation_hook(&scheduler_starvation_hook, 2048u);
        psprecomp::set_runtime_post_dispatch_hook(&post_dispatch_hook);

        g_wall_start = std::chrono::steady_clock::now();
        if (no_pace || portrait) g_wall_pacing_enabled = false;
        else enable_wall_clock_pacing();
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
                host.shutdown();
                window.destroy();
                return 2;
            }
            route_trace_active = true;
            log_line("[adhoc-trace] writing " + adhoc_trace_json);
        }
#endif
        if (g_trace) g_trace->state("entry", entry, virtual_time_us(), g_threads.current_uid, "module_start");
        try {
            rt.run(entry, max_dispatches);
            route_finish();
        } catch (...) {
            route_finish();
            throw;
        }
        rt.report_hle_histogram(40);
        if (g_mod_data_flush) g_mod_data_flush();
        stop_reason = rt.stop_reason();
        log_line("[boot] stopped: " + rt.stop_reason());
        std::cout << "stop_reason: " << rt.stop_reason() << "\n";
    } catch (const std::exception &ex) {
        log_line(std::string("[error] ") + ex.what());
        std::cerr << "gt_play error: " << ex.what() << "\n";
        host.shutdown();
        window.destroy();
        return 1;
    }
    host.shutdown();
    window.destroy();
    return gt::app::play_exit_status(stop_reason);
}
