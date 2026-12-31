// gt_native: boot harness of the native x64 build (note 65, G2 skeleton for G3).
//
// Order matters: .preinit_array reserves the guest arena before any initializer can grow the host heap into it,
// then the EBOOT is loaded at its guest addresses, the HLE is registered (trace hook first), the
// disc and memory stick are mounted, the kernel boot state of gt_headless is recreated, and the
// root thread enters native module_start on its fiber. Until the rewrite link exists
// (GT_NATIVE_REWRITE_LINK=OFF) module_start is a placeholder (module_start_placeholder.c), unless --code maps
// the game's code as a file of its own (gt_game_image.h).
#include "bench.hpp"
#include "crash_report.hpp"
#include "eboot_loader.hpp"
#include "game_image.hpp"
#include "guest_ram.hpp"
#include "gt_arena.h"
#include "gt_native_fn.h"
#include "native_host.hpp"
#include "native_kernel.hpp"
#include "recomp_bridge.hpp"
#include "pc_natives_native.hpp"
#include "platform/pc_settings.hpp"
#include "app/headless_control.hpp"
#include "app/picture_probe.hpp"
#ifndef _WIN32 // fork()
#include "recomp_verify.hpp"
#endif
#if GT_NATIVE_WINDOW
#include "mod/car_models.hpp"
#include "native_window.hpp"
#include "platform/input.hpp"
#endif

#include "core/core.hpp"
#include "ge/ge.hpp"
#include "ge/hdtex.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/pictures.hpp"
#include "mod/replace.hpp"
#include "mod/script_mods.hpp"
#include "mod/track_scenery.hpp"
#include "app/car_portrait.hpp"
#include "app/game_lock.hpp"
#include "app/save_list_view.hpp"
#include "app/launch_options.hpp"
#include "ge/softraster/softraster.hpp"
#include "tools/ge/softraster.hpp"
#include "ge/recording.hpp"
#include "mod/menu_pages.hpp"
#include "hle/hle.hpp"
#include "hle/savedata_list.hpp"
#if GT_NATIVE_WINDOW
extern "C" bool gt_hdart_draw(const std::uint8_t *svg, std::size_t svg_len, std::uint32_t width, std::uint32_t height,
                              std::uint8_t *out, std::size_t out_len); // rust/hdart
#endif

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <iterator>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#if GT_NATIVE_PLACEHOLDER_MODULE_START
extern "C" std::uint32_t gt_native_module_start(std::uint32_t arglen, std::uint32_t argp);
#elif GT_NATIVE_LINKED_GAME
// Provided by the rewrite link: one entry per guest function address (see gt_native_fn.h).
extern "C" const GtNativeFnEntry gt_native_fn_table[];
extern "C" const std::size_t gt_native_fn_table_count;
#endif

#if defined(__linux__)
// Linux: reserve before any library or C++ initializer can create [heap] inside the arena (brk is randomized).
extern "C" void gt_native_arena_preinit(int argc, char **argv, char **envp)
{
    (void)envp;
    (void)gt_arena_preinit_args(argc, argv);
}
extern "C" __attribute__((section(".preinit_array"), used))
void (*const gt_native_arena_preinit_slot)(int, char **, char **) = gt_native_arena_preinit;
#endif

namespace {
void usage()
{
    std::cerr << "usage: gt_native [--ram SIZE] [--elf PATH] [--game ISO|DIR] [--ms0 DIR] [--log PATH]\n"
                 "                 [--save-dir DIR] [--profile ID] [--profile-resolved PATH] [--mods-enabled]\n"
                 "                 [--builtin DIR] [--controls PATH] [--psp-language 1..8] [--fullscreen]\n"
                 "                 [--code PATH] [--trace PATH] [--trace-max-calls N] [--max-seconds S] [--no-pace]\n"
                 "                 [--stop-at-us N] [--wait-edges N] [--input-script PATH] [--font-dir DIR]\n"
                 "                 [--dump-code-pointers PATH] [--dump-image PATH]\n"
                 "                 [--recomp-list PATH] [--recomp-reached PATH] [--dump-frame-at US:PATH]\n"
                 "  --code PATH  the compiled game (tools/native/build_game.py), when it is not linked in;\n"
                 "               default: gt_game.bin in this program's folder\n"
                 "  --recomp-list PATH  run these EBOOT functions recompiled (recomp_bridge.hpp: \"all\",\n"
                 "               ADDR, ADDR-ADDR, \"!\" for native; later lines win)\n"
                 "  --recomp-reached PATH  write the recompiled functions the run entered (ELF addresses)\n"
                 "  --font-dir DIR  the game's PGF fonts (else GT_FONT_DIR, fonts/ beside the program,\n"
                 "               work/psp-fonts, runtime/fonts)\n"
                 "  --dump-frame-at US:PATH  PNG of the displayed frame at the first vblank from US on (repeatable)\n"
                 "  --save-list  show the save list screen without a window or with an input script (with --window it is\n"
                 "               shown anyway; else the first filled entry is taken)\n"
                 "  --window [--scale N] [--ge-backend exact|gpu] [--anisotropy N]  play in a window: keyboard/gamepad\n"
                 "               (controls.ini); drawn by the exact renderer, or by the GPU at N times 480x272\n"
                 "               with up to 16 texture samples along slanted surfaces\n"
                 "  --gpu NAME   with the GPU: the graphics card whose name contains NAME (any case), e.g. amd\n"
                 "  --list-gpus  the names of the graphics cards --gpu can take, one per line, then exit\n"
                 "  --upscale-textures 0|1|2  with the GPU: sharp edges in magnified pictures: 1 text and 2D images, 2 all\n"
                 "  --hd-art 0|1     with the GPU: menus, logos, gauges and text from hdart.zip beside the program (default 1)\n"
                 "  --hd-textures PATH  with the GPU: an HD texture pack of your own (zip or folder of PNG)\n"
                 "  --hd-tracks DIR  with the GPU: the joined HD tracks store (index.tsv inside)\n"
                 "  --fps N      with the GPU: up to N pictures a second, also between the game's 60; the game's speed\n"
                 "               stays the same (WSL shows 60 unless .wslgconfig raises it)\n"
                 "  --car-portrait OUT.png [--car LABEL[.COLOUR]]  no window: write a picture of one car with a\n"
                 "               transparent background and end; status 0 when it is written\n"
                 "  --ge-backend none  without --window: draw nothing\n"
                 "  --verify-native PATH  with --recomp-list: check the chosen functions' native bodies against\n"
                 "               their recompiled versions as the run calls them (recomp_verify.hpp), report to PATH\n"
                 "  --verify-only PATH  ELF addresses to check, one per line (default: all chosen)\n"
                 "  --verify-every  check every call, not just the 1st, 4th, 16th, 64th and 256th\n"
                 "  --control SOCKET  drive the run from another process (app/headless_control.hpp; no fork)\n"
                 "  --dump-ram PATH  write guest RAM (from 0x08000000) when the run ends\n"
                 "  --ram SIZE   guest arena size, 32M..3584M (default 512M); use the recompiled run's value\n"
                 "  --dump-code-pointers PATH  write the EBOOT's code-pointer words (guest address, target)\n"
                 "               as the loader finds them, then exit\n"
                 "  --dump-image PATH  write the loaded, relocated EBOOT image [load base, image end), then exit\n";
}
} // namespace

static int play(int argc, char **argv)
{
    // 1. Guest arena, before any other allocation can land in [0x08000000, +size).
    std::uint64_t ram = 0;
    if (gt_arena_ram_arg(argc, argv, &ram) != GT_ARENA_OK) {
        std::fputs("gt_native: --ram expects a size from 32M to 3584M (e.g. --ram 512M)\n", stderr);
        return 2;
    }
#if defined(__linux__)
    if (const gt_arena_status st = gt_arena_verify_preinit(ram); st != GT_ARENA_OK) {
        char conflict[768];
        if (gt_arena_describe_overlap(ram, conflict, sizeof conflict)) {
            std::fprintf(stderr, "gt_native: cannot reserve the guest arena at 0x%08x: guest arena range occupied by %s (os error %d)\n",
                         GT_ARENA_BASE, conflict, gt_arena_last_os_error());
            return 1;
        }
#else
    // No preinit hook; first thing in main, while the process has one thread and no driver libraries.
    if (const gt_arena_status st = gt_arena_reserve_in_main(ram, argc, argv); st != GT_ARENA_OK) {
#endif
        std::fprintf(stderr, "gt_native: cannot reserve the guest arena at 0x%08x (%s, os error %d)\n",
                     GT_ARENA_BASE, gt_arena_status_str(st), gt_arena_last_os_error());
        return 1;
    }
    if (gt_arena_check_image() != GT_ARENA_OK) {
        std::fprintf(stderr, "gt_native: image ends at %#lx, inside the guest arena\n",
                     static_cast<unsigned long>(gt_image_end()));
        return 1;
    }
    gt::native::install_crash_report();

    using namespace gt::core;
    std::filesystem::path ms0_root = "build/native-g2/memstick";
    bool no_pace = false;
    std::string dump_code_pointers;
    std::string dump_image;
    std::uint64_t stop_at_us = 0;
    std::uint32_t wait_edges = 0;
    std::string dump_ram;
    std::filesystem::path code_path;
    std::string recomp_list;
    std::string recomp_reached;
    bool windowed = false, save_list = false, parts = true;
    std::string verify_report;
    std::string verify_only;
    bool verify_every = false;
    std::unique_ptr<gt::app::HeadlessControl> control;
    g_stop_on_first_ge = false; // gt_headless's early exit; --stop-at-us and --max-seconds end this one
    std::filesystem::path bench_job;
    const int own_argc = argc;
    char **const own_argv = argv;
    std::vector<std::pair<std::uint64_t, std::string>> dump_frames;
    gt::app::LaunchOptions launch;
    launch.log = "build/native-g2/logs/run.log";
    std::vector<char *> host_argv;
    std::string launch_error;
    if (!gt::app::parse_launch_args(argc, argv, &launch, &host_argv, &launch_error)) {
        std::cerr << "gt_native: " << launch_error << "\n";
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
        const bool has_value = i + 1 < argc;
        if (arg == "--ram") ++i; // consumed above
        else if (arg.substr(0, 6) == "--ram=") {}
        else if (arg == "--ms0" && has_value) ms0_root = argv[++i];
        else if (arg == "--font-dir" && has_value) gt::hle::set_font_dir(argv[++i]);
        else if (arg == "--trace" && has_value) g_trace_path = argv[++i];
        else if (arg == "--trace-max-calls" && has_value) g_trace_max_calls = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--max-seconds" && has_value) g_wall_limit = std::strtod(argv[++i], nullptr);
        else if (arg == "--no-pace") no_pace = true;
        else if (arg == "--dump-code-pointers" && has_value) dump_code_pointers = argv[++i];
        else if (arg == "--dump-image" && has_value) dump_image = argv[++i];
        else if (arg == "--stop-at-us" && has_value) stop_at_us = std::strtoull(argv[++i], nullptr, 0);
        else if (arg == "--wait-edges" && has_value) wait_edges = static_cast<std::uint32_t>(std::strtoul(argv[++i], nullptr, 0));
        else if (arg == "--dump-ram" && has_value) dump_ram = argv[++i];
        else if (arg == "--code" && has_value) code_path = argv[++i];
        else if (arg == "--recomp-list" && has_value) recomp_list = argv[++i];
        else if (arg == "--recomp-reached" && has_value) recomp_reached = argv[++i];
        else if (arg == "--window") windowed = true;
        else if (arg == "--save-list") save_list = true;
        else if (arg == "--bench" && has_value) bench_job = argv[++i];
        else if (arg == "--no-parts") parts = false; // the main menu without its second page
#if GT_NATIVE_WINDOW
        else if (arg == "--list-gpus") {  // the launcher's list
            try {
                for (const std::string &name : gt::platform::graphics_cards()) std::cout << name << "\n";
                return 0;
            } catch (const std::exception &e) {
                std::cerr << "gt_native: " << e.what() << "\n";
                return 1;
            }
        }
#endif
#ifndef _WIN32
        else if (arg == "--verify-native" && has_value) verify_report = argv[++i];
        else if (arg == "--verify-only" && has_value) verify_only = argv[++i];
        else if (arg == "--verify-every") verify_every = true;
        else if (arg == "--control" && has_value) control = std::make_unique<gt::app::HeadlessControl>(argv[++i]);
#endif
        else if (arg == "--dump-frame-at" && has_value) {
            const std::string v = argv[++i];
            const auto colon = v.find(':');
            if (colon == std::string::npos) { std::cerr << "--dump-frame-at expects US:PATH\n"; return 2; }
            dump_frames.emplace_back(std::strtoull(v.substr(0, colon).c_str(), nullptr, 0), v.substr(colon + 1));
        }
        else if (arg == "--input-script" && has_value) {
            // Same loader and semantics as gt_headless --input-script (runtime/core).
            if (!load_scripted_inputs(argv[++i])) std::cerr << "failed to read input script\n";
        }
        else if (arg == "--help" || arg == "-h") { usage(); return 0; }
        else { std::cerr << "gt_native: unknown argument \"" << arg << "\"\n"; usage(); return 2; }
    }

    try {
        // Outlives the runtime's and the window's use of it: the host function "bench" points into it.
        gt::native::Benchmark bench(own_argc, own_argv, bench_job);
        if (bench.child()) no_pace = true;
        // The other fixed addresses, before windows, drivers and threads take memory.
#if !GT_NATIVE_LINKED_GAME
        if (code_path.empty()) code_path = gt::native::game_image_beside_program();
#endif
        const GtGameImage *game = code_path.empty() ? nullptr : &gt::native::load_game_image(code_path);
        // A bare file name ("run.log") has no parent directory to create.
        if (const auto log_dir = std::filesystem::path(log_path).parent_path(); !log_dir.empty())
            std::filesystem::create_directories(log_dir);
        g_log.open(log_path, std::ios::out | std::ios::trunc);
        log_line("[native] arena " + hex32(GT_ARENA_BASE) + " size=" + std::to_string(gt_arena_size()) +
                 " image_end=" + hex32(static_cast<std::uint32_t>(gt_image_end())));
#ifdef _WIN32
        // utf8.manifest, which Windows reads from 10 1903 on; an older one keeps its code page.
        if (const UINT page = GetACP(); page != CP_UTF8)
            log_line("[native] this Windows does not take UTF-8 as the code page (" + std::to_string(page) +
                     "): folders and files with letters outside that page are not found");
#endif

        // The test connection: --control above, else what the starting program asked for (gtmod dev, the Studio).
        if (!control) {
            try {
                control = gt::app::HeadlessControl::from_environment();
            } catch (const std::exception &e) {
                std::cerr << "gt_native: the test connection is not open: " << e.what() << "\n";
            }
        }
        gt::mod::g_mods_may_reload = control != nullptr;

        // The benchmark's part drives the second game from its start, not only once the second page is shown; a mod
        // can only be read again where the library is loaded from the start.
        gt::mod::g_wake_parts = bench.child() || (control && control->live());

        // 2. Disc, memory stick and mods.
        launch.parts = parts && !launch.builtin_dir.empty();
        if (std::string mount_error; !gt::app::mount_game(launch, ms0_root, &mount_error)) {
            std::cerr << "gt_native: " << mount_error << "\n";
            return 2;
        }

        // 3. Guest RAM in the arena, EBOOT at its guest addresses (recompiled loader).
        gt::native::GuestMappings mappings;
        auto rt = gt::native::make_arena_runtime(gt::native::hle_ram_size(gt_arena_size()), &mappings);
        // A picture for the launcher may be drawn beside a game: it touches no save.
        if (launch.car_portrait.empty()) gt::app::hold_game_lock(std::filesystem::path(log_path).parent_path() / "lock");
        log_line("[native] guest ram " + hex32(GT_ARENA_BASE) + "+" + std::to_string(mappings.ram_size >> 20) +
                 "M" + (mappings.ram_uncached_alias ? " uncached=" + hex32(gt::native::kUncachedRamAlias) : std::string()) +
                 (mappings.edram ? " edram=" + hex32(gt::native::kEdramBase) + " (mirrors, uncached 0x44000000)" : std::string()) +
                 (mappings.note.empty() ? std::string() : " missing: " + mappings.note));
        rt->set_game_root(game_root);
        gt::native::NativeHost host(*rt);
        host.set_stop_at_us(stop_at_us);
        if (wait_edges != 0u) host.set_wait_edges(wait_edges);
        gt::native::EbootImage img = gt::native::load_eboot(*rt, elf_path);
        gt::native::verify_import_table(img.imports, img.load_base);
        log_line("[boot] loaded " + elf_path.string() + " relocations=" + std::to_string(img.relocations.total) +
                 " code_pointer_words=" + std::to_string(img.code_pointers.size()));
        if (!dump_image.empty()) {
            // Instruction words as relocated by the loader: PRX immediates are segment-relative in the file.
            const auto ram = rt->memory().ram_view();
            std::ofstream out(dump_image, std::ios::out | std::ios::binary | std::ios::trunc);
            out.write(reinterpret_cast<const char *>(ram.data() + (img.load_base - GT_ARENA_BASE)),
                      static_cast<std::streamsize>(img.image_end - img.load_base));
            if (!out) throw psprecomp::Error("cannot write " + dump_image);
            log_line("[boot] wrote the relocated image " + hex32(img.load_base) + ".." + hex32(img.image_end) +
                     " to " + dump_image);
        }
        if (!dump_code_pointers.empty()) {
            // tools/native/missing_functions.py reads the loader's own list instead of re-deriving it.
            std::ofstream out(dump_code_pointers, std::ios::out | std::ios::trunc);
            out << "address\ttarget\n";
            for (const auto &w : img.code_pointers) out << hex32(w.address) << '\t' << hex32(w.target) << '\n';
            if (!out) throw psprecomp::Error("cannot write " + dump_code_pointers);
            log_line("[boot] wrote " + std::to_string(img.code_pointers.size()) + " code-pointer words to " +
                     dump_code_pointers);
        }
        if (!dump_image.empty() || !dump_code_pointers.empty()) return 0;

        // Without its fonts the game dies half a minute in: say so before anything opens.
        if (const std::string dir = gt::hle::fonts_missing_from(); !dir.empty()) {
            // Without its build folder, the launcher's next start builds the game anew.
            const std::string why = "the game's font files (*.pgf) are missing from " + dir +
                                    "; delete the game's build folder and start GT Beyond again";
            log_line("[native] " + why);
            std::cerr << "gt_native: " << why << "\n";
            return 2;
        }

        // 4. Guest -> native functions, then code-pointer words in .data/.rodata.
        const GtNativeFnEntry *functions = game != nullptr ? game->functions : nullptr;
        std::size_t function_count = game != nullptr ? *game->function_count : 0u;
#if GT_NATIVE_PLACEHOLDER_MODULE_START
        const GtNativeFnEntry start{img.entry(), reinterpret_cast<const void *>(&gt_native_module_start), nullptr};
        if (game == nullptr) {
            functions = &start;
            function_count = 1u;
            log_line("[native] placeholder module_start (no --code)");
        }
#elif GT_NATIVE_LINKED_GAME
        if (game != nullptr) throw psprecomp::Error("this gt_native has the game linked in: no --code");
        functions = gt_native_fn_table;
        function_count = gt_native_fn_table_count;
#else
        if (game == nullptr) throw psprecomp::Error("needs the compiled game: gt_game.bin in this program's folder, or --code");
#endif
        if (gt_native_fn_register(functions, function_count) != 0)
            throw psprecomp::Error("guest->native table maps one guest address to two functions");
        gt::native::index_crash_report_functions();
#if GT_NATIVE_RECOMP
        // Hybrid runs: the recompiled functions live in a Runtime of their own on the same guest RAM, so
        // their import stubs and dispatch tables stay apart from the host's.
        std::optional<psprecomp::Runtime> recomp_code;
        std::optional<gt::native::RecompBridge> recomp;
        if (!recomp_list.empty()) {
            std::ifstream in(recomp_list, std::ios::binary);
            if (!in) throw psprecomp::Error("cannot read " + recomp_list);
            recomp_code.emplace(mappings.ram_size, mappings.storage);
            psprecomp::register_generated_functions(*recomp_code);
            recomp.emplace(*recomp_code);
            recomp->select(std::string(std::istreambuf_iterator<char>(in), {}));
            recomp->install(game);
            const auto s = recomp->stats();
            log_line("[native] recompiled functions=" + std::to_string(s.selected) + " of " +
                     std::to_string(s.functions) + " (" + recomp_list + ")");
        }
#endif
        // The PC Options natives (built-in files) and their settings; without a window, made-up displays.
        std::vector<gt::pc::Display> displays{{"Display 1", 1080}, {"Display 2", 1440}};
#if GT_NATIVE_WINDOW
        if (windowed) displays = gt::platform::displays();
#endif
        static gt::pc::SettingsHost pc_host(launch.settings, std::move(displays));
#if GT_NATIVE_WINDOW
        // Without a window the Controls page still works; --control presses the keys.
        if (!windowed && !launch.settings.empty()) {
            if (!gt::input_load_controls(launch.controls.string())) gt::input_use_default_controls();
            pc_host.input = gt::platform::input_hooks();
        }
#endif
        pc_host.gpu = g_ge_backend_name == "gpu";
        pc_host.spare_memory = mappings.ram_size > gt::native::kHleRamSmall;
        gt::native::RecompBridge *bridge = nullptr;
#if GT_NATIVE_RECOMP
        if (recomp) bridge = &*recomp;
#endif
        if (!launch.builtin_dir.empty() || !launch.settings.empty() || launch.mods_active())
            gt::native::install_pc_natives(pc_host, bridge, [] { return pc_host.fog_scale(); });
        if (gt_native_fn_for_guest(img.entry()) == nullptr)
            throw psprecomp::Error("no native function for the EBOOT entry " + hex32(img.entry()));
        const auto reloc = gt::native::relocate_code_pointers(rt->memory(), img.code_pointers);
        log_line("[native] functions=" + std::to_string(gt_native_fn_count()) + " code_pointers_rewritten=" +
                 std::to_string(reloc.rewritten) + " unresolved=" + std::to_string(reloc.unresolved.size()));
#if !GT_NATIVE_RECOMP
        // The shipped program: nothing recompiled is linked, so every game function is the rewrite.
        log_line("[native] recompiled functions=0 of " + std::to_string(gt_native_fn_count()) +
                 " (none in this program)");
#endif

        // 5. GE (as gt_headless: exact software backend), trace, HLE.
        gt::GuestView view{};
        view.ram = const_cast<std::uint8_t *>(rt->memory().ram_view().data());
        view.ram_size = static_cast<std::uint32_t>(rt->memory().ram_view().size());
        view.vram = const_cast<std::uint8_t *>(rt->memory().vram_view().data());
        view.vram_size = rt->memory().vram_size();
        auto ge_engine = std::make_unique<gt::ge::GeEngine>(view);
        // Leaves out what is drawn flat on top of the scene, for the photo mode; else the exact renderer as it is.
        struct SceneRaster final : gt::ge::SoftRaster {
            using SoftRaster::SoftRaster;
            bool scene_only = false, scene = false;
            void begin_frame(std::uint32_t fb_addr, std::uint32_t fb_stride, gt::ge::PixelFormat format) override {
                if (std::exchange(target, fb_addr) != fb_addr) scene = false;
                SoftRaster::begin_frame(fb_addr, fb_stride, format);
            }
            void draw_ge_source(gt::ge::Primitive prim, const gt::ge::GeVertexSource *source, std::uint32_t count) override {
                if (scene_only) {
                    const gt::ge::GeRawVertices raw = source->raw();
                    const bool flat = raw.layout->through || raw.transform->projection[11] == 0.0f;
                    if (flat && scene) return;
                    scene |= !flat;
                }
                SoftRaster::draw_ge_source(prim, source, count);
            }
            std::uint32_t target = ~0u;
        };
        auto soft = std::make_unique<SceneRaster>(view);
        // "none" draws nothing: a run that only looks for a crash or a trace difference takes a quarter of the time.
        struct NoDrawing final : gt::ge::GeBackend {
            void begin_frame(std::uint32_t, std::uint32_t, gt::ge::PixelFormat) override {}
            void end_frame() override {}
            void set_state(const gt::ge::GeState &) override {}
            gt::ge::TextureHandle upload_texture(const gt::ge::TextureUpload &) override { return 1; }
            void release_texture(gt::ge::TextureHandle) override {}
            void draw(gt::ge::Primitive, const gt::ge::Vertex *, std::uint32_t) override {}
            void clear(const gt::ge::ClearDesc &) override {}
            bool wants_ge_vertices() const override { return true; }
            void draw_ge_source(gt::ge::Primitive, const gt::ge::GeVertexSource *, std::uint32_t) override {}
        } no_drawing;
        ge_engine->set_backend(g_ge_backend_name == "none" ? static_cast<gt::ge::GeBackend *>(&no_drawing) : soft.get());
        g_ge_engine = ge_engine.get();
#if GT_NATIVE_WINDOW
        std::unique_ptr<gt::native::NativeWindow> window;
        std::unique_ptr<gt::ge::HdTextures> hd;
        gt::pc::SettingsHost *hd_art_setting = nullptr; // set while Options may switch the drawings
        gt::pc::SettingsHost *hd_tracks_setting = nullptr; // set while Options may switch the track textures
        std::unique_ptr<gt::app::CarPortrait> portrait;
        if (!launch.car_portrait.empty()) {
            portrait = std::make_unique<gt::app::CarPortrait>(view, launch.car_portrait);
            ge_engine->set_backend(portrait.get());
            log_line(std::string("[portrait] drawn by ") + portrait->device());
        } else if (windowed) {
            // Flags win over the settings file.
            gt::pc::SettingsHost *pc = launch.settings.empty() ? nullptr : &pc_host;
            gt::platform::GpuGe::Options gpu_options;
            gpu_options.scale = launch.scale;
            if (pc && !launch.scale_given && pc->gpu) gpu_options.scale = gt::pc::render_scale(pc->picture_height());
            gpu_options.anisotropy = launch.anisotropy.value_or(pc ? pc->settings().anisotropy : 1);
            gpu_options.pictures_per_second = launch.fps.value_or(pc ? pc->settings().fps : 0);
            gpu_options.upscale_textures = launch.upscale_textures.value_or(pc ? pc->settings().upscale_textures : 0);
            gpu_options.device = launch.gpu.empty() && pc ? pc->settings().graphics_card : launch.gpu;
            window = std::make_unique<gt::native::NativeWindow>(
                g_ge_backend_name == "gpu" ? &view : nullptr, gpu_options, launch.fullscreen, launch.controls, pc, !bench.child());
            // Original for this run when the GPU cannot draw; the stored setting stays.
            if (window->gpu_backend() == nullptr) pc_host.gpu = false;
            if (window->gpu_backend() == nullptr && !gt::mod::replaced_pictures().empty())
                log_line("[mods] their pictures replace the game's only with Enhanced graphics");
            if (auto *gpu = window->gpu_backend()) {
                ge_engine->set_backend(gpu);
                soft.reset();
                ge_engine->car_mark = &gt::mod::car_mark;
                gt::mod::set_car_renderer({
                    .make = gt::platform::make_car_model,
                    .add = [gpu](std::shared_ptr<const gt::platform::CarModel> model, std::string &why) { return gpu->add_car(std::move(model), why); },
                    .drop = [gpu](std::uint32_t number) { gpu->drop_car(number); },
                });
                gt::mod::set_track_renderer({
                    .set = [gpu](std::shared_ptr<const gt::platform::TrackModel> track) { gpu->set_track(std::move(track)); },
                    .state = [gpu](std::string *why) { return gpu->track_state(why); },
                    .refusal = [gpu](const gt::track::Table &table) { return gpu->track_refusal(table); },
                });
                // COURSE,FILE,TIME,LIGHT: this scenery for the course with these files ("m001"), to look at it.
                if (const char *test = std::getenv("GT_TRACK_TEST")) {
                    std::vector<std::string> part(1);
                    for (const char *c = test; *c != 0; ++c)
                        if (*c == ',') part.emplace_back();
                        else part.back() += *c;
                    if (part.size() == 4) gt::mod::set_track_scenery(part[0], {part[1], part[3], static_cast<std::uint32_t>(std::atoi(part[2].c_str()))});
                }
                // NAME=FILE: this model in place of a car of the game, by the name of its files ("*" for all), to look at it.
                if (const char *test = std::getenv("GT_CAR_TEST")) {
                    const std::string_view text = test;
                    const std::size_t equals = text.find('=');
                    if (equals != std::string_view::npos) gt::mod::set_car_model(std::string(text.substr(0, equals)), text.substr(equals + 1));
                }
                // The flag wins over the settings file. A pack that cannot be read leaves the game as it is.
                std::filesystem::path pack = launch.hd_textures;
                if (pack.empty() && pc != nullptr) {
                    const std::string &stored = pc->settings().hd_textures;
                    pack = std::filesystem::path(std::u8string(stored.begin(), stored.end()));
                }
                {
                    // hdart.zip beside the program, as fonts/ is; GT_HDART names another.
                    gt::ge::HdTextures::Options options;
                    const char *art = std::getenv("GT_HDART");
                    options.drawings = art && *art ? std::filesystem::path(art) : gt::hle::program_dir() / "hdart.zip";
                    options.draw = gt_hdart_draw;
                    options.scale = gpu_options.scale;
                    options.pictures = gt::mod::hd_pictures();
                    options.replace = gt::mod::replaced_pictures();
                    options.later = gt::mod::new_pictures;  // the pictures of files made as the game shows them
                    if (!launch.hd_tracks.empty()) {
                        if (gpu->takes_bc7()) options.tracks = launch.hd_tracks;
                        else log_line("[hdtex] HD tracks not used: the graphics card cannot read BC7");
                    }
                    options.card_bytes = gpu->video_memory();
                    if (const char *mib = std::getenv("GT_HD_BUDGET_MB")) options.budget = std::strtoull(mib, nullptr, 10) << 20;
                    if (const char *threads = std::getenv("GT_HD_THREADS")) options.threads = static_cast<unsigned>(std::atoi(threads));
                    std::string why;
                    const auto from = std::chrono::steady_clock::now();
                    hd = gt::ge::HdTextures::open(pack, gt::ge::hd_table(), options, &why);
                    const std::string ms = std::to_string(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count());
                    if (!why.empty()) log_line("[hdtex] pack not used: " + why);
                    if (hd) {
                        const auto s = hd->stats();
                        log_line("[hdtex] drawings for " + std::to_string(s.drawings) + " pictures, " + std::to_string(s.outlines) +
                                 " letters; pack with " + std::to_string(s.pictures) + " pictures, " + std::to_string(s.named) +
                                 " textures of the game in the table; opened in " + ms + " ms");
                        hd->show_drawings = launch.hd_art.value_or(pc ? pc->settings().hd_art : 1) != 0;
                        hd_art_setting = pc && !launch.hd_art ? pc : nullptr;
                        hd->show_tracks = pc ? pc->settings().hd_tracks : true;
                        hd_tracks_setting = pc;
                        ge_engine->set_hd_textures(hd.get());
                        gt::mod::g_pictures_marked = true;
                        gt::hle::g_letter_written = [textures = hd.get()](const gt::hle::LetterWritten &l, const std::uint8_t *bytes) {
                            textures->wrote_letter({l.stride, l.height, l.font, l.code, l.x, l.y, l.width, l.rows}, bytes);
                        };
                    }
                }
                gt::mod::set_track_textures(hd.get());
            }
        }
        if (window) {
            auto *gpu = window->gpu_backend();
            gt::app::PhotoMode::Host photo;
            photo.effects = gpu != nullptr;
            photo.scale = window->scale();
            photo.language = g_psp_language;
            photo.course = &gt::app::course_name;
            photo.draw = gt_hdart_draw;
            const char *art = std::getenv("GT_HDART");
            photo.drawings = art && *art ? std::filesystem::path(art) : gt::hle::program_dir() / "hdart.zip";
            photo.folder = gt::native::pictures_folder() / "GT Beyond";
            photo.show_folder = &gt::native::show_folder;
            photo.take = [gpu, raster = soft.get()](const gt::platform::GpuGe::Photo &p, std::uint32_t &w, std::uint32_t &h, gt::platform::PhotoFault &fault) {
                if (gpu != nullptr) return gpu->photo(p, w, h, fault);
                std::uint32_t across = 0, down = 0;
                const std::uint32_t *px = raster->present_pixels(&across, &down);
                std::vector<std::uint32_t> out;
                if (px == nullptr) return fault = gt::platform::PhotoFault::NoPicture, out;
                w = across * p.scale, h = down * p.scale;
                out.resize(std::size_t{w} * h);
                for (std::uint32_t y = 0; y < h; ++y)
                    for (std::uint32_t x = 0; x < w; ++x) out[std::size_t{y} * w + x] = px[std::size_t{y / p.scale} * across + x / p.scale];
                return out;
            };
            window->photo = std::make_unique<gt::app::PhotoMode>(std::move(photo));
        }
#else
        if (windowed || !launch.car_portrait.empty()) throw psprecomp::Error("this gt_native was built without SDL3 (GT_NATIVE_WINDOW)");
#endif
#if GT_NATIVE_RECOMP && !defined(_WIN32)
        if (!verify_report.empty() && recomp) {
            std::vector<std::uint32_t> only;
            std::ifstream addresses(verify_only);
            for (std::string v; std::getline(addresses, v);)
                if (!v.empty()) only.push_back(static_cast<std::uint32_t>(std::strtoul(v.c_str(), nullptr, 16)));
            gt::native::start_native_verify(*rt, verify_report, only, verify_every, [raster = soft.get()] {
                if (raster) raster->after_fork(); // its worker threads stay in the parent
            });
        }
#endif
#if GT_NATIVE_WINDOW
        bench.attach(window.get(), pc_host, *rt, launch, ms0_root);
#else
        bench.attach(nullptr, pc_host, *rt, launch, ms0_root);
#endif
        std::unique_ptr<gt::ge::GeRecorder> recorder;  // control command gerec
        using gt::ge::RecordOp;
        std::unique_ptr<gt::app::PictureProbe> probe; // control command picture: draws the same lists again
        const auto recorded = [&recorder, &probe](RecordOp op, std::initializer_list<std::uint32_t> args, auto &&call) -> int {
            if (probe) probe->before();
            if (recorder) recorder->before();
            const int rc = call();
            if (recorder && !recorder->after(op, args, rc)) recorder.reset();
            if (probe) probe->after();
            return rc;
        };
        const auto word = [](int v) { return static_cast<std::uint32_t>(v); };
        std::optional<std::vector<gt::app::FoundPicture>> pictured;
        bool drew = false;
        g_ge_ops.enqueue = [&](std::uint32_t list, std::uint32_t stall, int cbid, std::uint32_t arg, bool head) {
            const int rc = recorded(RecordOp::Enqueue, {list, stall, word(cbid), arg, head ? 1u : 0u},
                                    [&] { return ge_engine->enqueue(list, stall, cbid, arg, head); });
            if (probe) probe->engine().enqueue(list, stall, cbid, arg, head);
            return rc;
        };
        g_ge_ops.list_sync = [&](int id, int mode) {
            return recorded(RecordOp::ListSync, {word(id), word(mode)}, [&] { return ge_engine->list_sync(id, mode); });
        };
        g_ge_ops.draw_sync = [&](int mode) {
            return recorded(RecordOp::DrawSync, {word(mode)}, [&] { return ge_engine->draw_sync(mode); });
        };
        g_ge_ops.run = [&] {
            recorded(RecordOp::Run, {}, [&] { ge_engine->run(); return 0; });
            if (probe) probe->engine().run();
        };
        if (gt::mod::menu_pages().asleep()) {
            const std::uint32_t top = 0x08000000u + mappings.ram_size, memory = top - gt::mod::MenuPages::kMemory;
            if (mappings.ram_size > gt::native::kHleRamSmall)
                g_frame_done_hook = [engine = ge_engine.get(), view, memory](std::uint32_t picture, std::uint32_t stride) {
                    gt::mod::menu_pages().draw(*engine, view, memory, picture, stride);
                };
        }
        ge_engine->on_callback = [engine = ge_engine.get()](int cbid, int kind, std::uint32_t arg) {
            g_ge_pending_callbacks.push_back(PendingGeCallback{cbid, kind, arg, engine->callback_end_addr()});
        };
        g_pacer_present_hook = [&]() {
            if (!g_stop_request.empty()) {
                rt->stop(std::exchange(g_stop_request, {}));
                return;
            }
#if GT_NATIVE_WINDOW
            if (window && !window->begin_frame()) {
                rt->stop("window closed");
                return;
            }
            if (window && soft) soft->scene_only = window->photo->scene_only();
            bench.input();
            if (hd_art_setting) hd->show_drawings = hd_art_setting->settings().hd_art;
            if (hd_tracks_setting) hd->show_tracks = hd_tracks_setting->settings().hd_tracks;
#endif
            recorded(RecordOp::Vblank, {g_display_fb_top, g_display_fb_stride, ge_engine->context().cmd[0xD2] & 3u}, [&] {
                ge_engine->next_frame();
                ge_engine->flush();
                return 0;
            });
            if (!g_display_fb_valid) return;
            if (probe) {
                pictured = probe->vblank(g_display_fb_top);
                drew = probe->drew();
                if (pictured) probe.reset();
            }
#if GT_NATIVE_WINDOW
            if (portrait) {
                const auto end = portrait->displayed(
                    g_display_fb_top, static_cast<gt::ge::PixelFormat>(ge_engine->context().cmd[0xD2] & 3u), virtual_time_us());
                if (!end.empty()) rt->stop(end);
                return;
            }
#endif
            // The displayed frame, or null while the GPU back end draws.
            std::uint32_t w = 0, h = 0;
            const auto displayed = [&]() -> const std::uint32_t * {
                if (!soft) return nullptr;
                soft->present(g_display_fb_top, g_display_fb_stride,
                              static_cast<gt::ge::PixelFormat>(ge_engine->context().cmd[0xD2] & 3u));
                return soft->present_pixels(&w, &h);
            };
            const auto write_frame = [&](const std::string &path) {
                std::vector<std::uint32_t> frame; // a copy when the save list is drawn over it, or read from the GPU
                const std::uint32_t *px = nullptr;
#if GT_NATIVE_WINDOW
                if (window && window->gpu_backend() != nullptr) {
                    frame = window->gpu_backend()->read_framebuffer(
                        g_display_fb_top, static_cast<gt::ge::PixelFormat>(ge_engine->context().cmd[0xD2] & 3u), w, h);
                    px = frame.data();
                }
#endif
                if (px == nullptr) px = displayed();
                if (px == nullptr) return false;
                if (const auto *list = gt::hle::savedata::shown_save_list()) {
                    if (frame.empty()) frame.assign(px, px + std::size_t{w} * h);
                    gt::app::draw_save_list(*list, frame.data(), w, h);
                    px = frame.data();
                }
                return gt::ge::write_png_rgb(path, px, w, h);
            };
            bench.vblank(write_frame);
#if GT_NATIVE_WINDOW
            if (window) {
                const std::uint32_t *px = displayed();
                window->present(px, w, h);
            }
#endif
            if (control) {
                control->shot = write_frame;
                control->reload = [&](const std::string &id) {
                    const std::size_t before = gt::mod::hd_pictures().size();
                    const auto say = [](const std::string &line) { log_line(line); };
                    auto answer = gt::mod::reload_mod(
                        id, say,
                        [](const std::string &path, const std::vector<std::uint8_t> &bytes) { return g_vfs.put_aside(path, bytes); },
                        [&](const std::vector<gt::mod::ProfileMod> &mods) {
                            const auto now = gt::mod::find_replacements(mods, say);
                            gt::mod::replace_sounds(now.sounds, say);
#if GT_NATIVE_WINDOW
                            if (hd) {
                                hd->replace(now.pictures);
                                ge_engine->forget_textures();
                            }
#endif
                        });
#if GT_NATIVE_WINDOW
                    for (std::size_t i = before; hd && i < gt::mod::hd_pictures().size(); ++i) hd->add(gt::mod::hd_pictures()[i]);
#else
                    (void)before;
#endif
                    return answer;
                };
                const auto look = [&](std::string (*words)(const std::vector<gt::app::FoundPicture> &)) {
                    return [&, words](int x, int y) {
                        pictured.reset();
                        probe.reset(); // the end of one turns off what the next turns on
                        probe = std::make_unique<gt::app::PictureProbe>(view, *ge_engine, x, y, &gt::mod::car_mark);
                        return gt::app::HeadlessControl::Answer([&pictured, &drew, words]() -> std::optional<std::string> {
                            if (!pictured) return std::nullopt;
                            if (!drew) return "error: the game draws nothing now; ask again when the screen moves";
                            return "ok " + words(*pictured);
                        });
                    };
                };
                control->picture = look(gt::app::found_line);
                control->find = look(gt::app::found_json);
#if GT_NATIVE_WINDOW
                if (window) control->next_click = [&](auto taker) { window->next_click(std::move(taker)); };
#endif
#if GT_NATIVE_WINDOW
                control->key = [](const std::string &name) { return gt::input_capture_press(name); };
#endif
                control->set = [&](const std::string &name, int value) { return pc_host.set(name, value); };
                control->render = [&](bool on) { ge_engine->set_drawing(on); };
                control->record_ge = [&](const std::string &path, std::uint32_t frames) {
                    recorder = std::make_unique<gt::ge::GeRecorder>(view, *ge_engine, path, frames);
                };
#if GT_NATIVE_WINDOW
                if (hd) control->art = [&](bool on) { hd->show_drawings = on; hd_art_setting = nullptr; };
#endif
#ifndef _WIN32
                control->after_fork = [] { ::_exit(1); }; // guest memory is shared with the parent
#endif
                control->serve(*rt);
            }
            for (auto &[at_us, path] : dump_frames) {
                const std::uint64_t now_us = virtual_time_us();
                if (path.empty() || now_us < at_us || !write_frame(path)) continue;
                log_line("[dump] wrote " + path + " at " + std::to_string(now_us) + " us");
                path.clear(); // written
            }
        };
        if (!g_trace_path.empty()) {
            g_trace = std::make_unique<gt::trace::Writer>(g_trace_path, "gt-native", "m2", "boot_to_first_ge");
            g_trace->set_stack_mask_provider([] { return gt::core::g_thread_stack_ranges; });
            // Only the words the loader relocated: any other word that happens to equal a native
            // function address (MIPS instructions in .text do) is guest data.
            std::vector<std::uint32_t> relocated;
            relocated.reserve(img.code_pointers.size());
            for (const auto &w : img.code_pointers) relocated.push_back(w.address);
            std::sort(relocated.begin(), relocated.end());
            g_trace->set_word_normalizer([relocated = std::move(relocated)](std::uint32_t addr, std::uint32_t w) {
                if (!std::binary_search(relocated.begin(), relocated.end(), addr)) return w;
                const std::uint32_t guest =
                    gt_guest_for_native_fn(reinterpret_cast<const void *>(static_cast<std::uintptr_t>(w)));
                return guest != 0u ? guest : w;
            });
            g_trace->set_guest_memory(rt->memory().ram_view().data(), GT_ARENA_BASE, rt->memory().ram_view().size());
            log_line("[trace] writing " + g_trace_path);
        }
        gt::native::register_import_stubs(*rt);
        gt::hle::register_all(*rt);
        // A player picks from the list; a scripted or headless run has nobody to answer it.
        gt::hle::savedata::enable_save_list(save_list || (windowed && g_scripted_inputs.empty() && !bench.child()));
        gt::native::register_native_functions(*rt);

        // 6. Kernel boot state of gt_headless, then module_start on the root thread's fiber.
        gt::native::KernelBoot boot{};
        boot.gp = img.module.gp;
        boot.entry = img.entry();
        boot.image_lo = img.load_base;
        boot.image_hi = img.image_end;
        gt::native::boot_kernel(*rt, boot);
        if (g_frame_done_hook) user_mem_reserve(0x08000000u + mappings.ram_size - gt::mod::MenuPages::kMemory, 0x08000000u + mappings.ram_size);
        g_wall_start = std::chrono::steady_clock::now();
        if (!no_pace && launch.car_portrait.empty()) enable_wall_clock_pacing();
        log_line("[boot] running from entry " + hex32(boot.entry));
        if (g_trace) g_trace->state("entry", boot.entry, virtual_time_us(), g_threads.current_uid, "module_start");
        host.run();
        bench.ended();
        if (g_mod_data_flush) g_mod_data_flush();
#ifndef _WIN32
        gt::native::finish_native_verify(rt->stop_reason());
#endif
        if (windowed) {
            const double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - g_wall_start).count();
            const double guest = static_cast<double>(virtual_time_us()) / 1e6;
            std::cout << "[window] average speed " << std::lround(100.0 * guest / wall) << "% of real time over "
                      << std::lround(wall) << " s; " << g_pacer_skipped << " of " << g_pacer_vblanks << " frames late\n";
        }

        log_line("[boot] stopped: " + rt->stop_reason());
#if GT_NATIVE_WINDOW
        if (hd) {
            const auto s = hd->stats();
            log_line("[hdtex] textures bound " + std::to_string(s.binds) + ", of them drawings " + std::to_string(s.drawn) +
                     ", letters " + std::to_string(s.letters) + ", from the pack " + std::to_string(s.replaced) +
                     ", from mods " + std::to_string(s.modded) +
                     "; pictures loaded " + std::to_string(s.uploads) + ", thrown out " + std::to_string(s.evictions) +
                     ", unreadable " + std::to_string(s.failed) + "; memory " + std::to_string(s.resident >> 20) + " MiB, peak " +
                     std::to_string(s.peak >> 20) + " MiB; most upload time in one frame " + std::to_string(s.max_upload_ms) + " ms; the longest to make " +
                     std::to_string(s.max_make_ms) + " ms (" + s.slowest + "), to wait for " + std::to_string(s.max_wait) + " frames");
        }
#endif
        if (!dump_ram.empty()) {
            const auto ram = rt->memory().ram_view();
            std::ofstream(dump_ram, std::ios::binary)
                .write(reinterpret_cast<const char *>(ram.data()), static_cast<std::streamsize>(ram.size()));
        }
        log_line("[native] imports=" + std::to_string(host.stats().imports) + " calls=" +
                 std::to_string(host.stats().calls) + " fiber_switches=" + std::to_string(host.stats().switches) +
                 " fibers_peak=" + std::to_string(host.stats().fibers_peak) +
                 " loop_edges=" + std::to_string(host.stats().loop_edges));
#if GT_NATIVE_RECOMP
        if (recomp) {
            const auto s = recomp->stats();
            const std::string line = "[native] recompiled functions entered=" + std::to_string(s.reached) + " of " +
                                     std::to_string(s.selected) + " chosen; calls native->recompiled=" +
                                     std::to_string(s.to_recomp) + " recompiled->native=" + std::to_string(s.to_native);
            log_line(line);
            std::cout << line << "\n";
            if (!recomp_reached.empty()) {
                std::ofstream out(recomp_reached, std::ios::out | std::ios::trunc);
                for (const std::uint32_t va : recomp->reached()) out << hex32(va) << '\n';
            }
        }
#endif
        std::cout << "stop_reason: " << rt->stop_reason() << "\n";
        if (windowed || !launch.car_portrait.empty()) return gt::app::play_exit_status(rt->stop_reason());
        return g_first_ge_seen ? 0 : 2;
#if GT_NATIVE_WINDOW
    } catch (const gt::native::NoGraphics &ex) {
        log_line(std::string("[error] no working graphics driver: ") + ex.what());
        std::cerr << "gt_native: no working graphics driver was found (" << ex.what() << ")\n";
        return gt::native::kExitNoGraphics;
#endif
    } catch (const std::exception &ex) {
        log_line(std::string("[error] ") + ex.what());
        std::cerr << "gt_native: " << ex.what() << "\n";
        return 1;
    }
}

// Ends without the exit handlers of the graphics driver: they unload its libraries while its own threads still
// compile shaders, which crashed after a clean stop and hid the status.
int main(int argc, char **argv)
{
    const int status = play(argc, argv);
    std::cout.flush();
    std::cerr.flush();
    gt::core::g_log.flush();
    std::fflush(nullptr);
    std::_Exit(status);
}
