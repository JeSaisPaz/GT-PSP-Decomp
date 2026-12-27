// sceUtilitySavedata: load and save one data file in ms0:/PSP/SAVEDATA/<game><save>/.
#include "hle/hle.hpp"
#include "hle/savedata_crypto.hpp"
#include "hle/savedata_list.hpp"
#include "hle/savedata_sfo.hpp"

#include <cstdio>
#include <optional>

namespace gt::hle {
namespace {
using namespace gt::core;

// SceUtilitySavedataParam offsets.
constexpr std::uint32_t kParamSize = 0x600u;
constexpr std::uint32_t kLanguage = 0x04u, kButtonSwap = 0x08u, kCancelled = 1u;
constexpr std::uint32_t kResult = 0x1Cu, kMode = 0x30u, kBind = 0x34u, kGameName = 0x3Cu, kSaveName = 0x4Cu,
                        kSaveNameList = 0x60u, kFileName = 0x64u, kDataBuf = 0x74u, kDataBufSize = 0x78u,
                        kDataSize = 0x7Cu, kSfo = 0x80u, kIcon0 = 0x584u, kKey = 0x5DCu;
enum Mode : std::uint32_t { AutoLoad, AutoSave, Load, Save, ListLoad, ListSave };
constexpr std::uint32_t kLoadNoData = 0x80110307u, kLoadParam = 0x80110308u, kLoadFileNotFound = 0x80110309u,
                        kLoadAccess = 0x80110305u, kSaveAccess = 0x80110385u, kSaveParam = 0x80110388u;

bool read_file(const std::string &path, std::vector<std::uint8_t> &out) {
    gt::vfs::Stat st{};
    if (g_vfs.getstat(path, &st) != 0) return false;
    const int fd = g_vfs.open(path, gt::vfs::PSP_O_RDONLY, 0);
    if (fd < 0) return false;
    out.resize(static_cast<std::size_t>(st.st_size));
    const std::int64_t got = g_vfs.read(fd, out.data(), st.st_size);
    g_vfs.close(fd);
    return got == st.st_size;
}

bool write_file(const std::string &path, std::span<const std::uint8_t> data) {
    return g_vfs.put_file(path, {reinterpret_cast<const char *>(data.data()), data.size()});
}

bool is_dir(const std::string &path) {
    gt::vfs::Stat st{};
    return g_vfs.getstat(path, &st) == 0 && (st.st_mode & 0x1000u) != 0u;
}

std::uint32_t load(Runtime &rt, std::uint32_t p, const std::string &dir, const std::string &file) {
    auto &mem = rt.memory();
    if (file.empty()) return kLoadParam;
    if (!is_dir(dir)) return kLoadNoData;
    gt::vfs::Stat st{};
    if (g_vfs.getstat(dir + "/" + file, &st) != 0) return kLoadFileNotFound;
    std::vector<std::uint8_t> data, sfo;
    if (!read_file(dir + "/" + file, data)) return kLoadAccess;
    // PARAM.SFO marks a mode-5 encrypted save; the game passes the key.
    bool crypted = false;
    if (data.size() > 16u && read_file(dir + "/PARAM.SFO", sfo) && savedata::sfo_encrypted(sfo)) {
        std::array<std::uint8_t, 16> key{};
        for (std::uint32_t i = 0; i < 16u; ++i) key[i] = mem.load8(p + kKey + i);
        std::vector<std::uint8_t> plain;
        crypted = savedata::mode5_decrypt(data, key, plain);
        if (crypted) data = std::move(plain);
    }
    const auto size = static_cast<std::uint32_t>(data.size());
    const std::uint32_t buf = mem.load32(p + kDataBuf);
    if (size > mem.load32(p + kDataBufSize) || (size != 0u && !mem.contains(buf, size))) return kLoadParam;
    if (size != 0u) mem.copy_in(buf, data);
    mem.store32(p + kDataSize, size);
    // The game's bind check wants bind & 3 == 1; 1021 is what PPSSPP reports after a load.
    mem.store32(p + kBind, 1021u);
    log_line("[savedata] loaded \"" + dir + "/" + file + "\" " + std::to_string(size) + " B" +
             (crypted ? " (mode5 decrypted)" : ""));
    if (file == "GAME.DAT" && g_career_loaded) g_career_loaded();
    return 0u;
}

std::uint32_t save(Runtime &rt, std::uint32_t p, const std::string &game, const std::string &name,
                   const std::string &dir, const std::string &file) {
    auto &mem = rt.memory();
    const std::uint32_t buf = mem.load32(p + kDataBuf), size = mem.load32(p + kDataSize);
    if (file.empty() || (size != 0u && !mem.contains(buf, size))) return kSaveParam;
    for (const std::string &d : {std::string("ms0:/PSP"), std::string("ms0:/PSP/SAVEDATA"), dir})
        if (!is_dir(d) && g_vfs.mkdir(d) != 0) return kSaveAccess;
    const auto bytes = [&](std::uint32_t at, std::uint32_t n) {
        return std::span<const std::uint8_t>(n != 0u ? mem.raw_pointer(at, n) : nullptr, n);
    };
    savedata::SfoInfo info;
    info.title = mem.read_c_string(p + kSfo, 0x80u);
    info.savedata_title = mem.read_c_string(p + kSfo + 0x80u, 0x80u);
    info.detail = mem.read_c_string(p + kSfo + 0x100u, 0x400u);
    info.parental_level = mem.load8(p + kSfo + 0x500u);
    info.directory = game + name;
    info.data_file = file;
    // The game reads its career into 65,536 bytes: a larger one would never load again, so the old one stays.
    if (file == "GAME.DAT" && size > 0x10000u) {
        log_line("[savedata] \"" + dir + "/" + file + "\" not saved: " + std::to_string(size) + " B are more than the game can load");
        return kSaveAccess;
    }
    const bool career = file == "GAME.DAT" && g_career_saving;
    const std::span<const std::uint8_t> data = bytes(buf, size);
    if (career) g_career_saving({reinterpret_cast<const char *>(data.data()), data.size()});
    const bool written = write_file(dir + "/" + file, data);
    if (career) g_career_saved(written);
    if (!written || !write_file(dir + "/PARAM.SFO", savedata::build_sfo(info))) return kSaveAccess;
    // icon0, icon1, pic1, snd0: {buf, buf_size, size, reserved}
    static constexpr const char *kExtra[] = {"ICON0.PNG", "ICON1.PMF", "PIC1.PNG", "SND0.AT3"};
    for (std::uint32_t i = 0; i < 4u; ++i) {
        const std::uint32_t at = mem.load32(p + kIcon0 + i * 16u), n = mem.load32(p + kIcon0 + i * 16u + 8u);
        if (n != 0u && mem.contains(at, n) && !write_file(dir + "/" + kExtra[i], bytes(at, n))) return kSaveAccess;
    }
    log_line("[savedata] saved \"" + dir + "/" + file + "\" " + std::to_string(size) + " B");
    if (g_mod_data_flush) g_mod_data_flush();
    return 0u;
}

// saveNameList entries are 20-byte names ending at an empty one.
std::vector<std::string> save_name_list(Runtime &rt, std::uint32_t p) {
    std::vector<std::string> names;
    std::uint32_t at = rt.memory().load32(p + kSaveNameList);
    while (at != 0u && rt.memory().contains(at, 20u) && rt.memory().load8(at) != 0u) {
        names.push_back(rt.memory().read_c_string(at, 20u));
        at += 20u;
    }
    return names;
}

// Does what the parameter block asks; in the list modes with the entry the player chose, or without a screen.
std::uint32_t execute(Runtime &rt, std::uint32_t p, const std::string *chosen = nullptr) {
    auto &mem = rt.memory();
    const std::uint32_t mode = mem.load32(p + kMode);
    const std::string game = mem.read_c_string(p + kGameName, 13u);
    const std::string file = mem.read_c_string(p + kFileName, 13u);
    std::string name = mem.read_c_string(p + kSaveName, 20u);
    const std::string root = "ms0:/PSP/SAVEDATA/" + game;
    if (mode == ListLoad || mode == ListSave) {
        if (chosen != nullptr) {
            name = *chosen;
        } else {
            // No screen: load takes the first occupied slot, save the first empty one (else the first).
            const auto names = save_name_list(rt, p);
            const auto pick = std::find_if(names.begin(), names.end(), [&](const std::string &n) {
                return is_dir(root + n) == (mode == ListLoad);
            });
            if (pick != names.end()) name = *pick;
            else if (mode == ListLoad || names.empty()) return kLoadNoData;
            else name = names.front();
        }
        for (std::uint32_t i = 0; i < 20u; ++i)
            mem.store8(p + kSaveName + i, i < name.size() ? static_cast<std::uint8_t>(name[i]) : 0u);
    }
    switch (mode) {
    case AutoLoad: case Load: case ListLoad: {
        const std::uint32_t rc = load(rt, p, root + name, file);
        if (rc != 0u) mem.store32(p + kDataSize, 0u);
        return rc;
    }
    case AutoSave: case Save: case ListSave:
        return save(rt, p, game, name, root + name, file);
    default:
        log_line("[savedata] mode " + std::to_string(mode) + " not implemented");
        return kLoadParam;
    }
}

// Status sequence measured against PPSSPP v2.0's boot load: none (0x80110005), 11x init(1), running(2)
// until the second Update, finished(3), and 0 after ShutdownStart.
enum class Status { None, Init, Running, Finished, Shutdown };
Status g_status = Status::None;
std::uint32_t g_polls = 0u, g_updates = 0u;

bool g_list_enabled = false;
std::optional<savedata::SaveList> g_list; // the screen that is up
std::uint32_t g_list_param = 0u;

std::string date_text(const gt::vfs::DateTime &t, std::uint32_t language) {
    const bool day_first = language == 2u || language == 3u;
    char text[32];
    std::snprintf(text, sizeof text, "%02u/%02u/%04u %02u:%02u", day_first ? t.day : t.month,
                  day_first ? t.month : t.day, t.year, t.hour, t.minute);
    return text;
}

// The list screen of a list mode; nothing when the request is one execute() refuses anyway.
std::optional<savedata::SaveList> make_list(Runtime &rt, std::uint32_t p) {
    auto &mem = rt.memory();
    const std::uint32_t mode = mem.load32(p + kMode);
    const std::string root = "ms0:/PSP/SAVEDATA/" + mem.read_c_string(p + kGameName, 13u);
    const std::string file = mem.read_c_string(p + kFileName, 13u);
    const auto names = save_name_list(rt, p);
    if ((mode != ListLoad && mode != ListSave) || file.empty() || names.empty()) return std::nullopt;
    savedata::SaveList list;
    list.saving = mode == ListSave;
    list.language = mem.load32(p + kLanguage);
    if (mem.load32(p + kButtonSwap) == 0u) std::swap(list.accept, list.back);
    bool has_new = false;
    for (const std::string &name : names) {
        const std::string dir = root + name;
        gt::vfs::Stat st{};
        savedata::SaveSlot slot;
        slot.name = name;
        slot.used = g_vfs.getstat(dir + "/" + file, &st) == 0;
        if (slot.used) {
            std::vector<std::uint8_t> sfo;
            if (read_file(dir + "/PARAM.SFO", sfo)) {
                slot.title = savedata::sfo_string(sfo, "SAVEDATA_TITLE");
                slot.detail = savedata::sfo_string(sfo, "SAVEDATA_DETAIL");
            }
            if (gt::vfs::DateTime written{}; g_vfs.modified(dir + "/" + file, &written))
                slot.date = date_text(written, list.language);
            if (!read_file(dir + "/ICON0.PNG", slot.icon)) slot.icon.clear();
        } else if (list.saving && !has_new) {
            // The one place a new save goes, shown with what will be written there.
            has_new = true;
            list.cursor = list.slots.size();
            slot.title = mem.read_c_string(p + kSfo + 0x80u, 0x80u);
            slot.detail = mem.read_c_string(p + kSfo + 0x100u, 0x400u);
            const std::uint32_t at = mem.load32(p + kIcon0), n = mem.load32(p + kIcon0 + 8u);
            if (n != 0u && mem.contains(at, n)) slot.icon.assign(mem.raw_pointer(at, n), mem.raw_pointer(at, n) + n);
        } else {
            continue;
        }
        list.slots.push_back(std::move(slot));
    }
    if (list.slots.empty()) list.page = savedata::SaveList::Page::NoData;
    return list;
}

// The buttons the player holds, the stick counting as the D-pad.
std::uint32_t pad_buttons() {
    std::uint32_t buttons = g_ctrl_buttons;
    std::uint8_t lx = g_ctrl_lx, ly = g_ctrl_ly, accel = 0, brake = 0;
    apply_scripted_input(virtual_time_us(), buttons, lx, ly, accel, brake);
    if (ly < 64u) buttons |= 0x10u;
    if (ly > 192u) buttons |= 0x40u;
    if (lx < 64u) buttons |= 0x80u;
    if (lx > 192u) buttons |= 0x20u;
    return buttons;
}

void finish_list(Runtime &rt) {
    const savedata::SaveList list = std::move(*g_list);
    g_list.reset();
    const std::uint32_t p = g_list_param;
    std::uint32_t result = kCancelled;
    if (list.page == savedata::SaveList::Page::NoData) result = kLoadNoData;
    else if (list.confirmed) result = execute(rt, p, &list.slots[list.cursor].name);
    if (!list.saving && result != 0u) rt.memory().store32(p + kDataSize, 0u);
    rt.memory().store32(p + kResult, result);
    log_line("[savedata] list closed save=\"" + rt.memory().read_c_string(p + kSaveName, 20) + "\" result=" + hex32(result));
}
}  // namespace

namespace savedata {
void enable_save_list(bool on) { g_list_enabled = on; }
const SaveList *shown_save_list() { return g_list && g_status != Status::Init ? &*g_list : nullptr; }
}  // namespace savedata

void register_savedata(psprecomp::Runtime &rt) {
    const auto reg = [&rt](std::uint32_t nid, std::function<void(Runtime &, AllegrexContext &)> fn) {
        hle_register(rt, "sceUtility", nid, std::move(fn));
    };
    reg(0x50C4CD57u, [](Runtime &rt, AllegrexContext &ctx) { // InitStart(param)
        const std::uint32_t p = ctx.gpr[4];
        if (!rt.memory().contains(p, kParamSize) || !g_vfs_ready) { ctx.set_gpr(2, 0x80110002u); return; }
        g_status = Status::Init;
        g_polls = g_updates = 0u;
        g_list = g_list_enabled ? make_list(rt, p) : std::nullopt;
        g_list_param = p;
        if (g_list) {
            log_line("[savedata] list opened mode=" + std::to_string(rt.memory().load32(p + kMode)) + " entries=" +
                     std::to_string(g_list->slots.size()));
            ctx.set_gpr(2, 0u);
            return;
        }
        const std::uint32_t result = execute(rt, p);
        rt.memory().store32(p + kResult, result);
        log_line("[savedata] InitStart mode=" + std::to_string(rt.memory().load32(p + kMode)) + " save=\"" +
                 rt.memory().read_c_string(p + kGameName, 13) + rt.memory().read_c_string(p + kSaveName, 20) +
                 "\" file=\"" + rt.memory().read_c_string(p + kFileName, 13) + "\" result=" + hex32(result));
        ctx.set_gpr(2, 0u);
    });
    reg(0x8874DBE0u, [](Runtime &, AllegrexContext &ctx) { // GetStatus()
        if (g_status == Status::Init && ++g_polls >= 12u) g_status = Status::Running;
        static constexpr std::uint32_t kValue[] = {0x80110005u, 1u, 2u, 3u, 0u};
        ctx.set_gpr(2, kValue[static_cast<int>(g_status)]);
    });
    reg(0xD4B95FFBu, [](Runtime &rt, AllegrexContext &ctx) { // Update(frames)
        if (g_status == Status::Running) {
            if (g_list) {
                if (g_list->step(pad_buttons())) finish_list(rt), g_status = Status::Finished;
            } else if (++g_updates >= 2u) {
                g_status = Status::Finished;
            }
        }
        ctx.set_gpr(2, 0u);
    });
    reg(0x9790B33Cu, [](Runtime &, AllegrexContext &ctx) { // ShutdownStart()
        g_status = Status::Shutdown;
        g_list.reset();
        ctx.set_gpr(2, 0u);
    });
}
}  // namespace gt::hle
