#include "app/launch_options.hpp"

#include "app/car_portrait.hpp"
#include "core/core.hpp"
#include "mod/api/gtts_host.hpp"
#include "mod/api/host_cars.hpp"
#include "mod/car_models.hpp"
#include "mod/pictures.hpp"
#include "mod/replace.hpp"
#include "mod/save_store.hpp"
#include "mod/script_mods.hpp"
#include "mod/sound_packages.hpp"
#include "mod/track_scenery.hpp"
#include "mod/tables/content.hpp"
#include "mod/tables/courses.hpp"
#include "mod/engine_sound.hpp"
#include "mod/tables/garage_park.hpp"
#include "mod/tables/maker_names.hpp"
#include "vfs/vol.hpp"

#include <cstdio>
#include <fstream>
#include <memory>

#include <cstdlib>
#include <string_view>

namespace gt::app {
namespace {

// A file the game would open, read the way the volume reader takes it.
class GameFile final : public gt::vfs::ByteFile {
public:
    explicit GameFile(const char *path) : fd_(gt::core::g_vfs.open(path, 1 /* read */, 0)) {}
    GameFile(const GameFile &) = delete;
    GameFile &operator=(const GameFile &) = delete;
    ~GameFile() override {
        if (fd_ >= 0) gt::core::g_vfs.close(fd_);
    }
    bool open() const { return fd_ >= 0; }
    std::uint64_t size() const override {
        const std::int64_t end = gt::core::g_vfs.lseek(fd_, 0, SEEK_END);
        return end < 0 ? 0u : static_cast<std::uint64_t>(end);
    }
    std::uint64_t read(std::uint64_t off, void *dst, std::uint64_t len) override {
        if (gt::core::g_vfs.lseek(fd_, static_cast<std::int64_t>(off), SEEK_SET) < 0) return 0u;
        const std::int64_t got = gt::core::g_vfs.read(fd_, dst, static_cast<std::int64_t>(len));
        return got < 0 ? 0u : static_cast<std::uint64_t>(got);
    }

private:
    int fd_;
};

// Base tables for the mods' table patches, from the disc's GT.VOL. Mods are not mounted yet.
std::function<bool(const std::string &, std::vector<std::uint8_t> *)> disc_tables() {
    auto file = std::make_shared<GameFile>("disc0:/PSP_GAME/USRDIR/GT.VOL");
    std::shared_ptr<gt::vfs::Volume> volume;
    return [file, volume](const std::string &path, std::vector<std::uint8_t> *out) mutable {
        if (!file->open()) return false;
        if (!volume) volume = gt::vfs::Volume::load(*file);
        const gt::vfs::VolEntry *entry = volume->find(path);
        return entry != nullptr && volume->read_entry(*entry, *file, *out);
    };
}

// The tracks seen at earlier starts of this preset.
std::vector<gt::mod::tables::Course> known_courses() {
    std::vector<gt::mod::tables::Course> known;
    const auto &store = gt::save::mod_store();
    for (const std::string &id : store.keys(gt::mod::tables::kCourseOwner)) {
        gt::mod::tables::Course course;
        if (const std::string *record = store.get(gt::mod::tables::kCourseOwner, id);
            record && gt::mod::tables::course_from_record(id, *record, &course))
            known.push_back(std::move(course));
    }
    return known;
}

// The files of the mods' tracks, each read when the game first asks for it.
void add_course_files(const std::vector<gt::mod::tables::CourseFile> &files, std::vector<gt::vfs::Vfs::ModOverride> &out) {
    for (const auto &file : files) {
        std::error_code error;
        const auto size = std::filesystem::file_size(file.source, error);
        if (error || size > UINT32_MAX) continue;
        gt::vfs::Vfs::ModOverride ov;
        ov.path = file.path;
        ov.size = static_cast<std::uint32_t>(size);
        ov.make = [source = file.source, size] {
            std::vector<std::uint8_t> bytes(size);
            std::ifstream in(source, std::ios::binary);
            if (!in.read(reinterpret_cast<char *>(bytes.data()), static_cast<std::streamsize>(size)))
                gt::core::log_line("[mods] cannot read " + source.string());
            return bytes;
        };
        out.push_back(std::move(ov));
        // crs/<name>x is the pack of the course the game calls <name>. A time of day with a light of its own is drawn by
        // our renderer; without one the pack holds all there is to see, and the game draws it.
        if (std::filesystem::path light = file.source; !file.track.empty() && std::filesystem::exists(light.replace_extension(".light"), error))
            gt::mod::set_track_scenery(file.path.substr(4, 4), {file.track, light, file.time});
    }
}

} // namespace

bool parse_launch_args(int argc, char **argv, LaunchOptions *out, std::vector<char *> *host_argv,
                       std::string *error) {
    host_argv->assign(argv, argv + 1);
    std::vector<std::string> args(argv + 1, argv + argc);
    std::vector<std::string> save_args;
    if (!gt::mod::parse_profile_launch_args(args, &out->profile, &save_args, error) ||
        !gt::save::parse_save_scope_flags(save_args, &out->save, error))
        return false;
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string_view flag = args[i];
        const auto value = [&](std::string *v) {
            if (i + 1 >= args.size()) {
                *error = std::string(flag) + " requires a value";
                return false;
            }
            *v = args[++i];
            return true;
        };
        const auto number = [&](std::uint32_t lo, std::uint32_t hi, std::uint32_t *n) {
            std::string v;
            if (!value(&v)) return false;
            char *end = nullptr;
            const unsigned long x = std::strtoul(v.c_str(), &end, 10);
            if (v.empty() || *end != '\0' || x < lo || x > hi) {
                *error = std::string(flag) + " expects " + std::to_string(lo) + " to " + std::to_string(hi);
                return false;
            }
            *n = static_cast<std::uint32_t>(x);
            return true;
        };
        std::string v;
        if (flag == "--mods" || flag == "--mods-enabled") continue;
        if (flag == "--profile" || flag == "--save-dir" || flag == "--profile-resolved") {
            if (!value(&v)) return false;
        } else if (flag == "--elf") {
            if (!value(&v)) return false;
            out->elf = v;
        } else if (flag == "--game") {
            if (!value(&v)) return false;
            out->game = v;
        } else if (flag == "--log") {
            if (!value(&out->log)) return false;
        } else if (flag == "--ge-backend") {
            if (!value(&out->ge_backend)) return false;
            if (out->ge_backend != "exact" && out->ge_backend != "gpu" && out->ge_backend != "none") {
                *error = "--ge-backend must be exact, gpu or none";
                return false;
            }
        } else if (flag == "--scale") {
            if (!number(1u, 16u, &out->scale)) return false;
            out->scale_given = true;
        } else if (flag == "--fullscreen") {
            out->fullscreen = true;
        } else if (flag == "--controls") {
            if (!value(&v)) return false;
            out->controls = v;
        } else if (flag == "--anisotropy" || flag == "--fps") {
            std::uint32_t n = 0;
            const bool aniso = flag == "--anisotropy";
            if (!number(aniso ? 1u : 0u, aniso ? 16u : 1000u, &n)) return false;
            (aniso ? out->anisotropy : out->fps) = n;
        } else if (flag == "--upscale-textures") {
            std::uint32_t n = 0;
            if (!number(0u, 2u, &n)) return false;
            out->upscale_textures = n;
        } else if (flag == "--hd-art") {
            std::uint32_t n = 0;
            if (!number(0u, 1u, &n)) return false;
            out->hd_art = n;
        } else if (flag == "--gpu") {
            if (!value(&out->gpu)) return false;
        } else if (flag == "--hd-textures") {
            if (!value(&v)) return false;
            out->hd_textures = v;
        } else if (flag == "--hd-tracks") {
            if (!value(&v)) return false;
            out->hd_tracks = v;
        } else if (flag == "--settings") {
            if (!value(&v)) return false;
            out->settings = v;
        } else if (flag == "--mods-list") {
            if (!value(&v)) return false;
            out->mods_list = v;
        } else if (flag == "--made-dir") {
            if (!value(&v)) return false;
            out->made_dir = v;
        } else if (flag == "--tracks-dir") {
            if (!value(&v)) return false;
            out->tracks_dir = v;
        } else if (flag == "--psp-language") {
            if (!number(1u, 8u, &out->psp_language)) return false;
        } else if (flag == "--builtin") {
            if (!value(&v)) return false;
            out->builtin_dir = v;
        } else if (flag == "--music-dir") {
            if (!value(&v)) return false;
            out->music_dir = v;
        } else if (flag == "--car-portrait") {
            if (!value(&v)) return false;
            out->car_portrait = v;
        } else if (flag == "--car") {
            if (!value(&out->car)) return false;
        } else {
            host_argv->push_back(argv[i + 1]);
        }
    }
    return true;
}

bool mount_game(const LaunchOptions &options, const std::filesystem::path &memstick, std::string *error) {
    using namespace gt::core;
    if (!options.car_portrait.empty()) {
        const auto page = car_portrait_page(options.car);
        if (page.empty()) {
            *error = "--car expects LABEL or LABEL.COLOUR, as in car/thumbnail_L: r34_gtr_v_99.00";
            return false;
        }
        // No memory stick and no mods: the picture is the same for every player, and no save is touched.
        g_psp_language = options.psp_language;
        g_vfs.mount("disc0:", options.game);
        g_vfs.mount("umd0:", options.game);
        g_vfs.set_mods({}, page);
        g_vfs_ready = true;
        return true;
    }
    // Profile-scoped save isolation: vanilla uses the standard stick, modded profiles --save-dir or
    // profiles/<id>/memstick.
    const bool mods_active = options.mods_active();
    gt::save::SaveScope scope;
    if (!gt::save::SaveScope::from_launch(memstick, options.save.profile_id, options.save.save_dir, mods_active,
                                          &scope, error) ||
        !scope.ensure(error))
        return false;
    g_psp_language = options.psp_language;
    gt::sound::music_dir() = options.music_dir;
    // Under every user mod, and never a "mod": the save folder does not move.
    g_vfs.set_builtin_dir(options.builtin_dir);
    g_vfs.mount("disc0:", options.game);
    g_vfs.mount("umd0:", options.game);
    g_vfs.mount("ms0:", scope.ms0_root());
    gt::sound::disc() = disc_tables();  // the game's music, for gtts:sound
    if (mods_active || options.parts) {
        // What the mods and the game's own parts keep, beside the preset's saves; written after the game's save and at the end.
        auto &store = gt::save::mod_store();
        store.open(scope.save_dir());
        if (!store.note.empty()) log_line("[mods] " + store.note);
        g_career_saving = [](std::string_view bytes) { gt::save::mod_store().career_saving(bytes); };
        g_career_saved = [](bool written) { gt::save::mod_store().career_saved(written); };
        g_career_loaded = [] { gt::save::mod_store().career_loaded(); };
        g_mod_data_flush = [] {
            if (auto &s = gt::save::mod_store(); !s.flush()) log_line("[mods] " + s.note);
        };
    }
    if (options.parts && !options.mods_list.empty()) gt::mod::read_mods_list(options.mods_list);
    if (mods_active && options.profile.resolved_profile.empty()) g_vfs.add_override_dir("mods");
    const auto known = mods_active ? known_courses() : std::vector<gt::mod::tables::Course>{};
    // A preset that has seen a track keeps its place in the tables, whether or not a mod is left.
    if (!options.profile.resolved_profile.empty() || !known.empty()) {
        gt::mod::ModHostOptions host_options;
        host_options.schema_dir = "schemas/patches";
        host_options.read_base = disc_tables();
        host_options.made_dir = options.made_dir;
        host_options.tracks_dir = options.tracks_dir;
        host_options.known_courses = known;
        host_options.vanilla_save_root = scope.vanilla_save_dir();
        host_options.generated_root = scope.ms0_root().parent_path() / "generated";
        gt::mod::ModHost host;
        if (options.profile.resolved_profile.empty() ? !host.load(gt::mod::Profile{}, host_options, error)
                                                     : !host.load_file(options.profile.resolved_profile, host_options, error)) {
            *error = "mod profile: " + *error;
            return false;
        }
        // A mod's track brings the library from the start, though the mod has no script: a saved course is mended and
        // the track is put on the card before its race.
        if (!host.courses().empty()) gt::mod::g_wake_parts = true;
        for (const auto &mod : host.profile().mods) {
            log_line("[mods] " + mod.id + " " + mod.version);
            gt::sound::packages()[mod.id] = mod.path;
            if (!mod.converted.empty()) gt::sound::converted()[mod.id] = mod.converted;
            // No host runs the mod's hooks yet: say so instead of dropping them silently.
            if (!mod.script_patches.empty() || !mod.raw_hooks.empty())
                log_line("[mods] " + mod.id + ": script patches and raw hooks are not run by this host");
        }
        const auto log = [](const std::string &line) { log_line(line); };
        auto replaced = gt::mod::find_replacements(host.profile().mods, log);
        gt::mod::replaced_pictures() = std::move(replaced.pictures);
        gt::mod::replace_sounds(replaced.sounds, log);
        // The library sees to races on mods' tracks, also where no mod has a script.
        for (const auto &course : host.courses()) gt::mod::g_wake_parts |= !course.folder.empty();
        auto extra = gt::mod::script_overrides(host.profile().mods, log, host_options.read_base, options.parts);
        gt::mod::add_car_pictures(host.merge().content.pictures, host_options.read_base, options.parts, extra, log);
        gt::mod::add_car_models(host.merge().content.models, extra);
        add_course_files(host.merge().course_files, extra);
        auto &store = gt::save::mod_store();
        for (const auto &course : host.courses())
            if (!store.set(gt::mod::tables::kCourseOwner, course.id, gt::mod::tables::course_record(course)))
                log_line("[mods] track " + course.id + ": cannot be remembered beside the save");
        // Before the game can write a save that names one.
        if (!store.flush()) log_line("[mods] " + store.note);
        gt::mod::tables::set_courses(host.courses());
        host.apply_to_vfs(g_vfs, std::move(extra));
        for (const auto &warning : host.merge().content.warnings) log_line("[mods] " + warning);
        gt::mod::set_mod_cars(host.merge().content.cars);
        gt::mod::set_engines(host.merge().content.engines);
        gt::mod::set_new_makers(host.merge().content.makers);
        gt::mod::set_car_host(disc_tables(), host.merge().content.makers);
        for (const auto &conflict : host.merge().conflicts)
            log_line("[mods] patch conflict " + conflict.code + " " + conflict.key + " mods=" + conflict.mod_id +
                     (conflict.other_mod ? "/" + *conflict.other_mod : ""));
    } else if (options.parts) {
        g_vfs.set_mods({}, gt::mod::script_overrides({}, [](const std::string &line) { log_line(line); }, disc_tables(), true));
    }
    g_vfs_ready = true;
    return true;
}

std::string course_name(const std::string &label) {
    constexpr const char *kFolders[] = {"GB", "GB", "FR", "ES", "DE", "IT", "NL", "PT", "RU"};  // the PSP's languages
    static const std::vector<std::uint8_t> texts = [&] {
        std::vector<std::uint8_t> file;
        const char *folder = gt::core::g_psp_language < std::size(kFolders) ? kFolders[gt::core::g_psp_language] : "GB";
        if (!disc_tables()(std::string("projects/gt5m/arcade/") + folder + "/rtext.rt2", &file)) file.clear();
        return file;
    }();
    std::string name;
    // A course the other way round has the same name.
    return gt::mod::tables::rt2_get(texts, "CourseName", label.starts_with("r_") ? label.substr(2) : label, &name) ? name : label;
}

int play_exit_status(const std::string &stop_reason) {
    if (stop_reason == gt::mod::kStartAgain) return 5; // rust/launcher play.rs EXIT_AGAIN
    return stop_reason == "window closed" || stop_reason == "sceKernelExitGame requested" || stop_reason == kPortraitWritten ? 0 : 3;
}

} // namespace gt::app
