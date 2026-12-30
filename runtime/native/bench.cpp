// See bench.hpp.
#include "bench.hpp"

#include "app/launch_options.hpp"
#include "core/core.hpp"
#include "ge/engine.hpp"
#include "mod/api/host_bench.hpp"
#include "platform/pc_settings.hpp"
#if GT_NATIVE_WINDOW
#include "native_window.hpp"
#include "platform/input.hpp"

#include <SDL3/SDL.h>
#endif

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>
#include <thread>
#include <vector>

#include <cpuid.h>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>

#include <shellapi.h>
#else
#include <csignal>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#ifdef __linux__
#include <sys/prctl.h>
#endif
extern char **environ;
#endif

#ifndef GT_BEYOND_VERSION
#define GT_BEYOND_VERSION "0.0.0"
#endif

namespace gt::native {
namespace {

using gt::mod::Value;
using Clock = std::chrono::steady_clock;
using Path = std::filesystem::path;
using Args = std::vector<Path::string_type>;

constexpr std::uint32_t kFrames = 3600;  // one minute of the game's time
constexpr float kRunSeconds = 240.0f;    // a run that takes a PC longer ends there, and the result says so
constexpr std::size_t kCurve = 56;       // bars of a run's curve
constexpr std::size_t kKept = 20;        // results in the list
// Find the best settings: a step holds when its slowest 1 % still reach this, 60 with a fifth to spare.
constexpr float kHolds = 72.0f;
constexpr const char *kFolder = "gtbeyond-bench-";

// ---- Values and files.
std::optional<Value> read_json(const Path &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return std::nullopt;
    std::ostringstream text;
    text << in.rdbuf();
    std::string error;
    return gt::mod::json_parse(text.str(), error);
}

// Path::string() throws on Windows for letters outside the code page, and the names here are the player's: his folders,
// his game file, whatever lies among the temporary files. The text where it is all plain letters, else none.
std::string plain(const Path &path) {
    std::string text;
    for (const auto c : path.native()) {
        if (c < 0x20 || c > 0x7e) return {};
        text += static_cast<char>(c);
    }
    return text;
}

std::string utf8(const Path &path) {
    const std::u8string text = path.u8string();
    return {text.begin(), text.end()};
}

bool write_json(const Path &path, const Value &value) {
    std::string error;
    const auto text = gt::mod::json_write(value, error);
    if (!text) return false;
    Path part = path;
    part += ".new";
    std::ofstream out(part, std::ios::binary | std::ios::trunc);
    out << *text << '\n';
    out.close();
    std::error_code ec;
    if (out) std::filesystem::rename(part, path, ec);
    return out && !ec;
}

std::string text_of(const Value &value) {
    const std::string *text = value.text();
    return text != nullptr ? *text : std::string();
}

float number_of(const Value &value) { return value.number().value_or(0.0f); }

void set(Value::Map &map, std::string_view key, Value value) { map.emplace_back(std::string(key), std::move(value)); }

// ---- What the PC is.
std::string cpu_name() {
    unsigned int r[4] = {};
    if (__get_cpuid(0x80000000u, &r[0], &r[1], &r[2], &r[3]) == 0 || r[0] < 0x80000004u) return "x86-64 processor";
    char name[49] = {};
    for (unsigned int i = 0; i < 3; ++i) {
        __get_cpuid(0x80000002u + i, &r[0], &r[1], &r[2], &r[3]);
        std::memcpy(name + 16 * i, r, 16);
    }
    std::string out = name;
    out.erase(0, out.find_first_not_of(' '));
    out.erase(out.find_last_not_of(' ') + 1);
    return out;
}

std::string os_name() {
#ifdef _WIN32
    using Version = LONG(WINAPI *)(OSVERSIONINFOW *);
    const auto version = reinterpret_cast<Version>(
        reinterpret_cast<void *>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")));
    OSVERSIONINFOW v{};
    v.dwOSVersionInfoSize = sizeof v;
    if (version == nullptr || version(&v) != 0) return "Windows";
    return "Windows " + std::to_string(v.dwBuildNumber >= 22000 ? 11 : v.dwMajorVersion) + " (build " +
           std::to_string(v.dwBuildNumber) + ")";
#else
    std::ifstream in("/etc/os-release");
    for (std::string line; std::getline(in, line);)
        if (line.starts_with("PRETTY_NAME=")) {
            std::string name = line.substr(12);
            std::erase(name, '"');
            return name;
        }
    return "Linux";
#endif
}

std::string now_text() {
    const std::time_t now = std::time(nullptr);
    std::tm t{};
#ifdef _WIN32
    localtime_s(&t, &now);
#else
    localtime_r(&now, &t);
#endif
    char out[32];
    std::strftime(out, sizeof out, "%Y-%m-%d %H:%M", &t);
    return out;
}

// ---- The second game's command line.
Args command_line(int argc, char **argv) {
#ifdef _WIN32
    (void)argc;
    (void)argv;
    int count = 0;
    wchar_t **wide = CommandLineToArgvW(GetCommandLineW(), &count);
    Args out(wide, wide + count);
    LocalFree(wide);
    return out;
#else
    return Args(argv, argv + argc);
#endif
}

Path program() {
#ifdef _WIN32
    wchar_t path[32768];
    const DWORD n = GetModuleFileNameW(nullptr, path, 32768);
    return Path(std::wstring(path, n));
#else
    std::error_code ec;
    const Path self = std::filesystem::read_symlink("/proc/self/exe", ec);
    return ec ? Path() : self;
#endif
}

long process_id() {
#ifdef _WIN32
    return static_cast<long>(GetCurrentProcessId());
#else
    return static_cast<long>(getpid());
#endif
}

bool alive(long pid) {
#ifdef _WIN32
    const HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, static_cast<DWORD>(pid));
    if (process == nullptr) return false;
    const bool running = WaitForSingleObject(process, 0) == WAIT_TIMEOUT;
    CloseHandle(process);
    return running;
#else
    return kill(static_cast<pid_t>(pid), 0) == 0;
#endif
}

// Folders of runs whose program was ended in the middle.
void sweep(const Path &temp) {
    std::error_code ec;
    for (const auto &entry : std::filesystem::directory_iterator(temp, ec)) {
        const std::string name = plain(entry.path().filename());
        if (!name.starts_with(kFolder)) continue;
        const long pid = std::strtol(name.c_str() + std::strlen(kFolder), nullptr, 10);
        if (pid > 0 && !alive(pid)) std::filesystem::remove_all(entry.path(), ec);
    }
}

// A folder of a run. The second game, or a program that looks at new files, may hold one open for a moment yet.
void remove_folder(const Path &folder) {
    std::error_code ec;
    for (int i = 0; i < 50; ++i) {
        std::filesystem::remove_all(folder, ec);
        if (!ec) return;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    gt::core::log_line("[bench] left behind, to be removed next time: " + utf8(folder) + ": " + ec.message());
}

// The second game. It dies with this one, however this one ends.
class Process {
public:
    bool start(const Path &exe, const Args &args) {
#ifdef _WIN32
        std::wstring line;
        for (const std::wstring &a : args) {
            // As CommandLineToArgvW reads it back.
            line += line.empty() ? L"\"" : L" \"";
            std::size_t slashes = 0;
            for (const wchar_t c : a) {
                if (c == L'\\') {
                    ++slashes;
                } else {
                    if (c == L'"') line.append(slashes + 1, L'\\');
                    slashes = 0;
                }
                line += c;
            }
            line.append(slashes, L'\\');
            line += L'"';
        }
        job_ = CreateJobObjectW(nullptr, nullptr);
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit{};
        limit.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject(job_, JobObjectExtendedLimitInformation, &limit, sizeof limit);
        STARTUPINFOW si{};
        si.cb = sizeof si;
        si.dwFlags = STARTF_USESTDHANDLES;
        si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
        si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
        si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
        PROCESS_INFORMATION pi{};
        // On this program's desktop, and without a console window however this one was started.
        if (!CreateProcessW(exe.c_str(), line.data(), nullptr, nullptr, TRUE, CREATE_SUSPENDED | CREATE_NO_WINDOW, nullptr,
                            nullptr, &si, &pi))
            return false;
        AssignProcessToJobObject(job_, pi.hProcess);
        AllowSetForegroundWindow(pi.dwProcessId);  // its window comes before ours
        ResumeThread(pi.hThread);
        CloseHandle(pi.hThread);
        process_ = pi.hProcess;
        return true;
#else
        std::vector<char *> argv;
        for (const std::string &a : args) argv.push_back(const_cast<char *>(a.c_str()));
        argv.push_back(nullptr);
        return posix_spawn(&pid_, exe.c_str(), nullptr, nullptr, argv.data(), environ) == 0;  // it asks to die with us itself
#endif
    }
    bool running() {
#ifdef _WIN32
        return process_ != nullptr && WaitForSingleObject(process_, 0) == WAIT_TIMEOUT;
#else
        if (pid_ > 0 && waitpid(pid_, nullptr, WNOHANG) != 0) pid_ = 0;
        return pid_ > 0;
#endif
    }
    ~Process() {
#ifdef _WIN32
        if (job_ != nullptr) CloseHandle(job_);  // ends it, if it still runs
        if (process_ != nullptr) {
            WaitForSingleObject(process_, 5000);
            CloseHandle(process_);
        }
#else
        if (running()) {
            kill(pid_, SIGKILL);
            waitpid(pid_, nullptr, 0);
        }
#endif
    }

private:
#ifdef _WIN32
    HANDLE process_ = nullptr, job_ = nullptr;
#else
    pid_t pid_ = 0;
#endif
};

// The player's command line without what names his career, his mods, his log and his settings; `keep_picture`
// false also without what overrides the settings of the picture.
Args child_args(const Args &own, const Path &job, bool has_settings, bool enhanced, bool keep_picture) {
    static constexpr std::string_view kWithValue[] = {
        "--ms0", "--save-dir", "--profile", "--profile-resolved", "--log", "--settings", "--input-script", "--control",
        "--max-seconds", "--stop-at-us", "--dump-ram", "--bench", "--dump-frame-at", "--trace", "--trace-max-calls",
        "--psp-language", "--fps"};
    static constexpr std::string_view kPicture[] = {"--scale", "--anisotropy", "--upscale-textures", "--hd-art", "--hd-textures"};
    Args out;
    std::string backend;
    for (std::size_t i = 0; i < own.size(); ++i) {
        const std::string flag = i == 0 ? std::string() : plain(own[i]);
        if (flag == "--mods" || flag == "--mods-enabled" || flag == "--no-pace") continue;
        if (std::find(std::begin(kWithValue), std::end(kWithValue), flag) != std::end(kWithValue)) {
            ++i;
        } else if (!keep_picture && std::find(std::begin(kPicture), std::end(kPicture), flag) != std::end(kPicture)) {
            ++i;
        } else if (flag == "--ge-backend" && i + 1 < own.size()) {
            backend = plain(own[++i]);
        } else {
            out.push_back(own[i]);
        }
    }
    const auto add = [&](const char *flag, const Path &value) {
        out.push_back(Path(flag).native());
        out.push_back(value.native());
    };
    if (has_settings) {
        add("--settings", job / "gt.settings");
        backend = enhanced ? "gpu" : "exact";
    }
    if (!backend.empty()) add("--ge-backend", backend);
    add("--ms0", job / "ms0");
    add("--log", job / "run.log");
    add("--bench", job);
    add("--psp-language", "1");  // the same frames for every player
    add("--fps", "0");           // no pictures between the game's frames: its frames are what is measured
    out.push_back(Path("--no-pace").native());
    return out;
}

// ---- What a run's frame times tell.
Value measured(std::string_view name, const std::vector<float> &frame, const std::vector<float> &busy,
               const std::vector<float> &card) {
    std::vector<float> slowest = frame;
    std::sort(slowest.begin(), slowest.end(), std::greater<>());
    const auto mean = [](const float *from, std::size_t n) {
        double sum = 0;
        for (std::size_t i = 0; i < n; ++i) sum += from[i];
        return static_cast<float>(sum / static_cast<double>(std::max<std::size_t>(n, 1)));
    };
    const std::size_t n = frame.size();
    const auto fps_of = [](float ms) { return ms > 0 ? 1000.0f / ms : 0.0f; };
    double card_sum = 0;
    std::size_t card_n = 0;
    for (const float ms : card)
        if (ms > 0) card_sum += ms, ++card_n;
    Value::List curve, peak;
    for (std::size_t i = 0; i < kCurve && n >= kCurve; ++i) {
        const std::size_t from = i * n / kCurve, to = (i + 1) * n / kCurve;
        curve.emplace_back(mean(frame.data() + from, to - from));
        peak.emplace_back(*std::max_element(frame.begin() + static_cast<std::ptrdiff_t>(from), frame.begin() + static_cast<std::ptrdiff_t>(to)));
    }
    Value::Map out;
    set(out, "name", std::string(name));
    set(out, "frames", static_cast<std::int32_t>(n));
    set(out, "seconds", mean(frame.data(), n) * static_cast<float>(n) / 1000.0f);
    set(out, "fps", fps_of(mean(frame.data(), n)));
    set(out, "low1", fps_of(mean(slowest.data(), std::max<std::size_t>(n / 100, 1))));
    set(out, "low01", fps_of(mean(slowest.data(), std::max<std::size_t>(n / 1000, 1))));
    set(out, "longest", n != 0 ? slowest.front() : 0.0f);
    set(out, "cpu", mean(busy.data(), busy.size()));
    set(out, "gpu", card_n != 0 ? static_cast<float>(card_sum / static_cast<double>(card_n)) : -1.0f);
    set(out, "curve", std::move(curve));
    set(out, "peak", std::move(peak));
    set(out, "cut", n < kFrames);
    return out;
}

// ---- The settings steps of "find the best settings", the finest first.
pc::PcSettings step(pc::PcSettings s, int level, std::uint32_t screen) {
    s.enhanced = true;
    if (level == 0) {
        s.resolution = 0;
        s.antialiasing = 2;
        s.anisotropy = 16;
        s.upscale_textures = 2;
        s.hd_art = true;
        s.track_detail = 0;
    } else if (level == 1) {
        s.resolution = screen > 1080 ? 1080 : screen > 720 ? 720 : 0;
        s.antialiasing = 1;
        s.anisotropy = 4;
        s.upscale_textures = 1;
        s.hd_art = true;
        s.track_detail = 0;
        s.colour_grade = s.bloom = s.vignette = 0;
    } else {
        s.resolution = screen > 544 ? 544 : 0;
        s.antialiasing = 0;
        s.anisotropy = 1;
        s.upscale_textures = 0;
        s.colour_grade = s.bloom = s.vignette = 0;
        s.hd_textures.clear();
        s.track_detail = 1;
        s.car_lighting = 0;
    }
    return s;
}

// The player's settings with GT Beyond's own values for the picture.
pc::PcSettings standard(const pc::PcSettings &own) {
    pc::PcSettings s;
    s.screen_mode = own.screen_mode;
    s.monitor = own.monitor;
    s.graphics_card = own.graphics_card;
    return s;
}

Value settings_value(const pc::PcSettings &s, bool enhanced, std::uint32_t height) {
    Value::Map out;
    set(out, "enhanced", enhanced);
    set(out, "width", static_cast<std::int32_t>(480 * (enhanced ? pc::render_scale(height) : 1)));
    set(out, "height", static_cast<std::int32_t>(272 * (enhanced ? pc::render_scale(height) : 1)));
    set(out, "resolution", static_cast<std::int32_t>(height));
    set(out, "antialiasing", static_cast<std::int32_t>(s.antialiasing));
    set(out, "anisotropy", static_cast<std::int32_t>(s.anisotropy));
    set(out, "upscale", static_cast<std::int32_t>(s.upscale_textures));
    set(out, "hdArt", s.hd_art);
    set(out, "hdPack", !s.hd_textures.empty());
    set(out, "colourGrade", s.colour_grade != 0);
    set(out, "bloom", s.bloom != 0);
    set(out, "vignette", s.vignette != 0);
    set(out, "clearAir", s.clear_air);
    return out;
}

// One result as text for a bug report, always in English.
std::string report(const Value &r) {
    std::string out = "GT Beyond " + text_of(r["version"]) + " benchmark, " + text_of(r["date"]) + "\n";
    out += "Processor: " + text_of(r["cpu"]) + "\nGraphics:  " + text_of(r["graphics"]);
    if (const std::string driver = text_of(r["driver"]); !driver.empty()) out += " (driver: " + driver + ")";
    out += "\nSystem:    " + text_of(r["os"]) + "\n";
    const Value &s = r["settings"];
    const auto on = [](const Value &v) { return v.boolean() != nullptr && *v.boolean(); };
    const auto number = [&](const Value &v) { return std::to_string(static_cast<int>(number_of(v))); };
    out += "Settings:  " + std::string(text_of(r["mode"]) == "mine" ? "own" : text_of(r["mode"])) + "; " +
           (on(s["enhanced"]) ? "enhanced renderer " : "original renderer ") + number(s["width"]) + "x" + number(s["height"]);
    if (on(s["enhanced"])) {
        static constexpr const char *kAa[] = {"no anti-aliasing", "FXAA", "SMAA"};
        out += std::string(", ") + kAa[std::clamp(static_cast<int>(number_of(s["antialiasing"])), 0, 2)];
        out += ", anisotropy " + number(s["anisotropy"]) + "x, sharp textures " + number(s["upscale"]);
        for (const auto &[key, name] : {std::pair{"hdArt", "HD drawings"}, {"hdPack", "HD texture pack"}, {"clearAir", "clear air"},
                                        {"colourGrade", "colour grade"}, {"bloom", "bloom"}, {"vignette", "vignette"}})
            if (on(s[key])) out += std::string(", ") + name;
    }
    out += "\n\nRun       average  slowest 1%  slowest 0.1%  longest ms  processor ms  graphics ms\n";
    if (const Value::List *runs = r["runs"].list()) {
        for (const Value &run : *runs) {
            char line[160], gpu[16] = "-";
            if (number_of(run["gpu"]) >= 0) std::snprintf(gpu, sizeof gpu, "%.2f", number_of(run["gpu"]));
            std::snprintf(line, sizeof line, "%-8s  %7.1f  %10.1f  %12.1f  %10.1f  %12.2f  %11s\n", text_of(run["name"]).c_str(),
                          number_of(run["fps"]), number_of(run["low1"]), number_of(run["low01"]), number_of(run["longest"]),
                          number_of(run["cpu"]), gpu);
            out += line;
        }
        for (const Value &run : *runs)
            if (const bool *cut = run["cut"].boolean(); cut != nullptr && *cut)
                out += "The " + text_of(run["name"]) + " run ended after " + std::to_string(static_cast<int>(kRunSeconds)) + " s, at " +
                       std::to_string(static_cast<int>(number_of(run["frames"]))) + " of " + std::to_string(kFrames) + " frames.\n";
    }
    return out;
}

} // namespace

struct Benchmark::State {
    Path job;  // of the second game
    Args own;
    psprecomp::Runtime *rt = nullptr;
    NativeWindow *window = nullptr;
    pc::SettingsHost *pc = nullptr;
    Path settings, results;
    bool enhanced = false;
    std::uint32_t scale_height = 272;

    // ---- the second game
    Value what;  // job.json
    std::string run;  // the run being measured, "" for none
    bool begin = false;
    bool shown = false;  // the window has had its first picture
    float limit = kRunSeconds, taken = 0;  // of the run being measured, in seconds
    Clock::time_point last{}, told{};
    std::vector<float> frame, busy;
    Value::List runs;
    bool written = false, armed = false;
    int lx = 128, accel = 0, brake = 0;
    Path shots;

    // ---- the player's game
    std::string pending;  // the mode asked for
    std::string left_words;  // "about {1} min left" in the player's language, for the second game to show
    Value::List place;       // where the window is: x, y, width, height, full screen, borderless, maximised
    bool hidden = false;
    std::string state;    // how the last one ended, until the page has read it

    bool child() const { return !job.empty(); }

    // Seconds until all runs are done, by the frames so far: -1 before there are any.
    float left() const {
        if (run.empty() || frame.size() < 60) return -1.0f;
        const float each = taken / static_cast<float>(frame.size());
        const Value::List *names = what["runs"].list();
        const std::size_t after = names != nullptr && names->size() > runs.size() + 1 ? names->size() - runs.size() - 1 : 0;
        return std::min(each * static_cast<float>(kFrames - frame.size()), std::max(limit - taken, 0.0f)) +
               static_cast<float>(after) * std::min(each * static_cast<float>(kFrames), limit);
    }

    void write(Value::Map result) {
        if (written) return;
        written = true;
        write_json(job / "result.json", Value(std::move(result)));
#ifdef _WIN32
        AllowSetForegroundWindow(ASFW_ANY);  // the player's game takes the front again
#endif
    }
    void fail(const std::string &why) {
        Value::Map out;
        set(out, "ok", false);
        set(out, "why", why);
        write(std::move(out));
        if (rt != nullptr) rt->stop("benchmark: " + why);
    }
    void done();
    void frame_done(const std::function<bool(const std::string &)> &capture);
    void measure_all(const std::function<bool()> &poll);
    std::optional<Value> one(const std::string &mode, const Value::List &runs, const pc::PcSettings *settings,
                             const Path &folder, const std::function<bool()> &poll);
    Value call(std::span<const Value> args);
};

// ---- The second game. ------------------------------------------------------------------------------------
void Benchmark::State::done() {
    Value::Map out;
    set(out, "ok", true);
    set(out, "date", now_text());
    set(out, "version", std::string(GT_BEYOND_VERSION));
    set(out, "cpu", cpu_name());
    set(out, "os", os_name());
    std::string graphics = "processor (original renderer)", driver;
#if GT_NATIVE_WINDOW
    if (window != nullptr && window->gpu_backend() != nullptr) {
        graphics = window->gpu_backend()->device_name();
        driver = window->gpu_backend()->driver_name();
    }
#endif
    set(out, "graphics", graphics);
    set(out, "driver", driver);
    set(out, "settings", settings_value(pc != nullptr ? pc->settings() : pc::PcSettings{}, enhanced, scale_height));
    set(out, "runs", std::move(runs));
    write(std::move(out));
    if (rt != nullptr) rt->stop("benchmark done");
}

void Benchmark::State::frame_done(const std::function<bool(const std::string &)> &capture) {
    const auto now = Clock::now();
#if GT_NATIVE_WINDOW
    platform::GpuGe *gpu = window != nullptr ? window->gpu_backend() : nullptr;
    if (!shown && window != nullptr) {
        shown = true;
        SDL_RaiseWindow(window->handle());
        std::ofstream(job / "up") << "up\n";  // the player's game may hide now
    }
#endif
    if (begin) {
        begin = false;
        taken = 0;
        frame.clear();
        busy.clear();
        frame.reserve(kFrames);
        busy.reserve(kFrames);
#if GT_NATIVE_WINDOW
        if (gpu != nullptr) gpu->start_timing();
#endif
        last = now;
        // For a clock outside the program to find the run in what it saw (CLOCK_MONOTONIC).
        gt::core::log_line("[bench] " + run + " from " + std::to_string(now.time_since_epoch().count()));
        return;
    }
    if (run.empty()) {
        // A second game that never gets to a run (a script that does not come) ends by itself.
        if (runs.empty() && gt::core::virtual_time_us() > 600'000'000ull) fail("stuck before the first run");
        return;
    }
    const float ms = std::chrono::duration<float, std::milli>(now - last).count();
    float waited = 0;
#if GT_NATIVE_WINDOW
    if (gpu != nullptr) waited = static_cast<float>(gpu->take_waited_ms());
#endif
    frame.push_back(ms);
    busy.push_back(std::max(ms - waited, 0.0f));
    taken += ms / 1000.0f;
    last = now;
    if (!shots.empty() && frame.size() % (kFrames / 4) == kFrames / 8) {
        capture((shots / (run + "_" + std::to_string(frame.size()) + ".png")).string());
        last = Clock::now();  // the picture is no part of the next frame
    }
#if GT_NATIVE_WINDOW
    if (window != nullptr && now - told >= std::chrono::seconds(1) && left() >= 0) {
        told = now;
        const int s = static_cast<int>(left());
        char title[96];
        std::snprintf(title, sizeof title, "GT Beyond benchmark - %d / %zu - %d:%02d left - Esc: stop",
                      static_cast<int>(runs.size()) + 1, what["runs"].list() != nullptr ? what["runs"].list()->size() : 1, s / 60, s % 60);
        window->set_title(title);
    }
#endif
    if (frame.size() < kFrames && taken < limit) return;
    std::vector<float> card;
#if GT_NATIVE_WINDOW
    if (gpu != nullptr) card = gpu->stop_timing();
#endif
    gt::core::log_line("[bench] " + run + " to " + std::to_string(now.time_since_epoch().count()));
    runs.push_back(measured(run, frame, busy, card));
    run.clear();
}

// ---- The player's game. ----------------------------------------------------------------------------------
std::optional<Value> Benchmark::State::one(const std::string &mode, const Value::List &names, const pc::PcSettings *chosen,
                                           const Path &folder, const std::function<bool()> &poll) {
    std::error_code ec;
    remove_folder(folder);
    std::filesystem::create_directories(folder / "ms0", ec);
    bool gpu = enhanced;
    if (!settings.empty()) {
        std::filesystem::copy_file(settings, folder / "gt.settings", std::filesystem::copy_options::overwrite_existing, ec);
        if (chosen != nullptr) {
            std::string error;
            if (!pc::save_pc_settings(folder / "gt.settings", *chosen, &error)) return std::nullopt;
            gpu = chosen->enhanced;
        } else if (pc != nullptr) {
            gpu = pc->settings().enhanced;
        }
    }
    Value::Map what_to_do;
    set(what_to_do, "runs", names);
    set(what_to_do, "window", place);
    set(what_to_do, "leftWords", left_words);
    if (!write_json(folder / "job.json", Value(std::move(what_to_do)))) return std::nullopt;
    Process process;
    if (!process.start(program(), child_args(own, folder, !settings.empty(), gpu, mode == "mine"))) return std::nullopt;
    while (process.running()) {
#if GT_NATIVE_WINDOW
        // Ours goes once the second window has its picture: the desktop is never seen between the two.
        if (!hidden && std::filesystem::exists(folder / "up", ec)) {
            hidden = true;
            SDL_HideWindow(window->handle());
        }
#endif
        if (!poll()) return std::nullopt;
    }
#if GT_NATIVE_WINDOW
    if (std::exchange(hidden, false)) SDL_ShowWindow(window->handle());
#endif
    auto result = read_json(folder / "result.json");
    if (!result || ((*result)["ok"].boolean() != nullptr && !*(*result)["ok"].boolean() && text_of((*result)["why"]) != "stopped")) {
        std::error_code copy;
        std::filesystem::copy_file(folder / "run.log", results.parent_path() / "benchmark-failed.log",
                                   std::filesystem::copy_options::overwrite_existing, copy);
    }
    return result;
}

void Benchmark::State::measure_all(const std::function<bool()> &poll) {
    const std::string mode = std::exchange(pending, std::string());
    std::error_code ec;
    const Path temp = std::filesystem::temp_directory_path(ec);
    sweep(temp);
    const Path folder = temp / (kFolder + std::to_string(process_id()));
    hidden = false;
    const pc::PcSettings mine = pc != nullptr ? pc->settings() : pc::PcSettings{};
    bool broken_off = false;
    const auto failed_or_stopped = [&](const std::optional<Value> &r) {
        if (r && (*r)["ok"].boolean() != nullptr && *(*r)["ok"].boolean()) {
            state = "done";
            return false;
        }
        state = broken_off || (r && text_of((*r)["why"]) == "stopped") ? "stopped" : "failed";
        return true;
    };
    const std::function<bool()> polled = [&] { return !(broken_off = !poll()); };
    std::optional<Value> result;
    Value::List tried;
    std::int32_t offer = -1;
    if (mode == "find") {
        const std::uint32_t screen = pc != nullptr && mine.resolution == 0 ? pc->picture_height() : 4320;
        for (int level = 0; level < 3 && offer < 0; ++level) {
            const pc::PcSettings s = step(mine, level, screen);
            result = one(mode, Value::List{Value("race")}, &s, folder, polled);
            if (failed_or_stopped(result)) break;
            if (const bool *drawn = (*result)["settings"]["enhanced"].boolean(); drawn == nullptr || !*drawn) {
                state = "nocard";  // the steps differ in what a graphics card draws
                break;
            }
            const Value::List *r = (*result)["runs"].list();
            if (r == nullptr || r->empty()) break;
            const float low = number_of((*r)[0]["low1"]);
            if (low >= kHolds) offer = level;
            Value::Map t;
            set(t, "level", level);
            set(t, "fps", number_of((*r)[0]["fps"]));
            set(t, "low1", low);
            set(t, "height", (*result)["settings"]["height"]);
            tried.emplace_back(std::move(t));
        }
    } else {
        const pc::PcSettings s = standard(mine);
        result = one(mode, Value::List{Value("menu"), Value("race"), Value("replay")}, mode == "standard" ? &s : nullptr, folder, polled);
        failed_or_stopped(result);
    }
    remove_folder(folder);
    if (state != "done" || !result || result->map() == nullptr) return;
    Value::Map kept = *result->map();
    std::erase_if(kept, [](const auto &member) { return member.first == "ok"; });
    set(kept, "mode", mode);
    if (mode == "find") {
        set(kept, "tried", std::move(tried));
        set(kept, "offer", offer);
    }
    Value::List all;
    all.emplace_back(std::move(kept));
    if (auto old = read_json(results); old && old->list() != nullptr)
        for (const Value &v : *old->list())
            if (all.size() < kKept) all.push_back(v);
    if (!write_json(results, Value(std::move(all)))) {
        gt::core::log_line("[bench] cannot write " + utf8(results));
        state = "failed";  // the page would show an older result as this one
    }
}

Value Benchmark::State::call(std::span<const Value> args) {
    using gt::mod::arg;
    const std::string what_asked = text_of(arg(args, 0));
    if (what_asked == "job") return child() ? what : Value();
    if (child()) {
        if (what_asked == "left") {
            // Only a PC so slow that it matters shows it on the picture: else every PC shows the same.
            const float seconds = left();
            const float all = seconds < 0 ? 0 : seconds + taken;
            return all > limit ? static_cast<std::int32_t>(seconds) : -1;
        } else if (what_asked == "begin") {
            run = text_of(arg(args, 1));
            begin = true;
        } else if (what_asked == "measuring") {
            return !run.empty();
        } else if (what_asked == "drive") {
            lx = std::clamp(arg(args, 1).integer() ? *arg(args, 1).integer() : 128, 0, 255);
            accel = std::clamp(arg(args, 2).integer() ? *arg(args, 2).integer() : 0, 0, 255);
            brake = std::clamp(arg(args, 3).integer() ? *arg(args, 3).integer() : 0, 0, 255);
        } else if (what_asked == "press") {
            gt::core::ScriptedInput press = gt::core::parse_pad(text_of(arg(args, 1)));
            press.start_us = gt::core::virtual_time_us();
            press.end_us = press.start_us + 100'000;
            gt::core::g_scripted_inputs.push_back(press);
        } else if (what_asked == "draw") {
            const bool *on = arg(args, 1).boolean();
            gt::core::g_ge_engine->set_drawing(on != nullptr && *on);
        } else if (what_asked == "done") {
            done();
        } else if (what_asked == "fail") {
            fail(text_of(arg(args, 1)));
        }
        return {};
    }
    if (what_asked == "results") {
        auto all = read_json(results);
        return all && all->list() != nullptr ? *all : Value(Value::List{});
    }
    if (what_asked == "start") {
        // The part asks with a boolean call: a hidden game (no window) has no second game to run, so false.
        if (window == nullptr) return false;
        const std::string mode = text_of(arg(args, 1));
        if (mode == "mine" || mode == "standard" || mode == "find") pending = mode;
        left_words = text_of(arg(args, 2));
        return !pending.empty();
    }
    if (what_asked == "state") return std::exchange(state, std::string());
    if (what_asked == "copy" || what_asked == "apply") {
        const auto all = read_json(results);
        const std::int32_t *i = arg(args, 1).integer();
        if (!all || all->list() == nullptr || i == nullptr || *i < 0 || static_cast<std::size_t>(*i) >= all->list()->size()) return false;
        const Value &r = (*all->list())[static_cast<std::size_t>(*i)];
        if (what_asked == "copy") {
#if GT_NATIVE_WINDOW
            return SDL_SetClipboardText(report(r).c_str());
#else
            return false;
#endif
        }
        const std::int32_t *level = r["offer"].integer();
        if (level == nullptr || *level < 0 || pc == nullptr || settings.empty()) return false;
        return pc->replace(step(pc->settings(), *level, pc->settings().resolution == 0 ? pc->picture_height() : 4320));
    }
    return {};
}

Benchmark::Benchmark(int argc, char **argv, std::filesystem::path job) : s_(std::make_unique<State>()) {
    s_->job = std::move(job);
    s_->own = command_line(argc, argv);
    if (!child()) return;
#ifdef __linux__
    prctl(PR_SET_PDEATHSIG, SIGKILL);
#endif
    s_->what = read_json(s_->job / "job.json").value_or(Value());
    if (const char *shots = std::getenv("GT_BENCH_SHOTS")) s_->shots = shots;
    if (const char *limit = std::getenv("GT_BENCH_LIMIT")) s_->limit = std::strtof(limit, nullptr);
}

Benchmark::~Benchmark() {
    gt::mod::g_bench = nullptr;
}

bool Benchmark::child() const { return s_->child(); }

void Benchmark::attach(NativeWindow *window, pc::SettingsHost &pc, psprecomp::Runtime &rt, const app::LaunchOptions &launch,
                       const std::filesystem::path &ms0) {
    State &s = *s_;
    s.window = window;
    s.pc = &pc;
    s.rt = &rt;
    s.settings = launch.settings;
    s.results = (launch.settings.empty() ? ms0 : launch.settings.parent_path()) / "benchmark.json";
#if GT_NATIVE_WINDOW
    s.enhanced = window != nullptr && window->gpu_backend() != nullptr;
#endif
    s.scale_height = launch.scale_given ? launch.scale * 272 : pc.picture_height();
    gt::mod::g_bench = [this](std::span<const Value> args) { return s_->call(args); };
    if (!child()) return;
    gt::core::g_audio_output_hook = nullptr;  // the game runs many times its speed
    gt::core::g_key_hook = nullptr;
    gt::core::g_rumble_hook = nullptr;
#if GT_NATIVE_WINDOW
    // In the place of the player's window: the same spot and size, full screen or borderless as that one is.
    const Value::List *at = s.what["window"].list();
    if (window == nullptr || at == nullptr || at->size() != 7) return;
    const auto n = [&](std::size_t i) { return static_cast<int>(number_of((*at)[i])); };
    SDL_Window *w = window->handle();
    SDL_SetWindowFullscreen(w, false);
    SDL_SyncWindow(w);
    SDL_SetWindowBordered(w, n(5) == 0);
    SDL_SetWindowPosition(w, n(0), n(1));
    if (n(6) != 0) {
        SDL_MaximizeWindow(w);
    } else {
        SDL_RestoreWindow(w);
        SDL_SetWindowSize(w, n(2), n(3));
    }
    if (n(4) != 0) SDL_SetWindowFullscreen(w, true);
#endif
}

void Benchmark::vblank(const std::function<bool(const std::string &)> &capture) {
    State &s = *s_;
    if (s.child()) {
        s.frame_done(capture);
        return;
    }
    if (s.pending.empty() || s.window == nullptr) return;
#if GT_NATIVE_WINDOW
    // Here the game stands between two frames: nothing of it moves while the second one runs.
    SDL_Window *window = s.window->handle();
    int x = 0, y = 0, w = 0, h = 0;
    SDL_GetWindowPosition(window, &x, &y);
    SDL_GetWindowSize(window, &w, &h);
    const SDL_WindowFlags flags = SDL_GetWindowFlags(window);
    s.place = Value::List{x, y, w, h, (flags & SDL_WINDOW_FULLSCREEN) != 0 ? 1 : 0, (flags & SDL_WINDOW_BORDERLESS) != 0 ? 1 : 0,
                          (flags & SDL_WINDOW_MAXIMIZED) != 0 ? 1 : 0};
    bool closed = false;
    s.measure_all([&closed] {
        for (SDL_Event e; SDL_PollEvent(&e);)
            if (e.type == SDL_EVENT_QUIT) closed = true;
        SDL_Delay(50);
        return !closed;
    });
    SDL_ShowWindow(window);
    SDL_SetHint(SDL_HINT_FORCE_RAISEWINDOW, "1");  // the front was the second window's; it is ours again
    SDL_RaiseWindow(window);
    SDL_SetHint(SDL_HINT_FORCE_RAISEWINDOW, "0");
    // Raising restores it on Windows: maximize it again if it was.
    if ((flags & SDL_WINDOW_MAXIMIZED) != 0) SDL_MaximizeWindow(window);
    if (closed) {
        s.rt->stop("window closed");
        return;
    }
    // What was held to break off must not press anything here. The window has to have the keyboard and the pad
    // again before they tell what is still held: half a second at least.
    for (int i = 0; i < 500; ++i) {
        for (SDL_Event e; SDL_PollEvent(&e);) {}
        const gt::CtrlState pad = gt::poll();
        if (i >= 50 && pad.buttons == 0) break;
        SDL_Delay(10);
    }
#else
    (void)capture;
#endif
}

void Benchmark::input() {
    State &s = *s_;
    if (!s.child()) return;
    bool off = (gt::core::g_ctrl_buttons & (0x2000u | 0x0008u)) != 0;  // circle, start
#if GT_NATIVE_WINDOW
    off = off || SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_ESCAPE];
#endif
    if (!off) s.armed = true;  // the press that started the benchmark does not end it
    else if (s.armed) s.fail("stopped");
    gt::core::g_ctrl_buttons = 0;
    gt::core::g_ctrl_lx = static_cast<std::uint8_t>(s.lx);
    gt::core::g_ctrl_ly = 128;
    gt::core::g_ctrl_accel = static_cast<std::uint8_t>(s.accel);
    gt::core::g_ctrl_brake = static_cast<std::uint8_t>(s.brake);
}

void Benchmark::ended() {
    State &s = *s_;
    if (s.child() && !s.written) s.fail("stopped");
}

} // namespace gt::native
