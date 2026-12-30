#include "game_image.hpp"

#include "gt_native_hle.h"
#include "mod/api/gtts_host.hpp"
#include "pc_natives_native.hpp"
#include "psprecomp/common.hpp"

#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#endif

extern "C" {
void gt_recomp_entry();
// runtime/vfpu/vfpu.cpp
std::uint32_t gt_vfpu_c_dot(const std::uint32_t *a, const std::uint32_t *b);
void gt_vfpu_c_sincos(std::uint32_t x, std::uint32_t *s, std::uint32_t *c);
std::uint32_t gt_vfpu_c_exp2(std::uint32_t x);
std::uint32_t gt_vfpu_c_rcp(std::uint32_t x);
std::uint32_t gt_vfpu_c_rsq(std::uint32_t x);
std::uint32_t gt_vfpu_c_sqrt(std::uint32_t x);
}

namespace gt::native {
/* Defined on the native host side (pc_natives_native.cpp); the image calls it through g_host. */
extern "C" GT_GUEST_ABI void record_hook_bridge(std::uint32_t which, std::uint32_t object, std::uint32_t self,
                                                std::int32_t argc, std::uint32_t argv, std::uint32_t fake_fn,
                                                std::uint32_t fake_value);

namespace {

// ELF-64, the fields a static image needs.
struct Header {
    unsigned char ident[16];
    std::uint16_t type, machine;
    std::uint32_t version;
    std::uint64_t entry, phoff, shoff;
    std::uint32_t flags;
    std::uint16_t ehsize, phentsize, phnum, shentsize, shnum, shstrndx;
};
struct Segment {
    std::uint32_t type, flags;
    std::uint64_t offset, vaddr, paddr, filesz, memsz, align;
};
constexpr std::uint32_t kLoad = 1u, kExecute = 1u, kWrite = 2u;
constexpr std::uint64_t kEnd = 0x80000000u; // the game keeps its addresses in 32-bit slots, some signed

constexpr std::uint64_t kGranule = 0x10000u; // what Windows can map; build_game.py links with it

// Zero-filled memory for data, private file pages for code and constants: nothing is writable and executable.
#ifdef _WIN32
struct ImageFile {
    HANDLE file, section{};
    explicit ImageFile(const std::filesystem::path &path)
        : file(CreateFileW(path.c_str(), GENERIC_READ | GENERIC_EXECUTE, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr))
    {
        if (file != INVALID_HANDLE_VALUE) section = CreateFileMappingW(file, nullptr, PAGE_EXECUTE_WRITECOPY, 0, 0, nullptr);
    }
    ~ImageFile()
    {
        if (section != nullptr) CloseHandle(section);
        if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    }
    bool map(std::uint64_t at, std::uint64_t offset, std::uint64_t size, bool code) const
    {
        void *want = reinterpret_cast<void *>(at);
        DWORD old = 0;
        return MapViewOfFileEx(section, FILE_MAP_COPY | (code ? FILE_MAP_EXECUTE : 0u), static_cast<DWORD>(offset >> 32u),
                               static_cast<DWORD>(offset), size, want) == want &&
               VirtualProtect(want, size, code ? PAGE_EXECUTE_READ : PAGE_READONLY, &old) != 0;
    }
};

bool map_data(std::uint64_t at, std::uint64_t size)
{
    void *want = reinterpret_cast<void *>(at);
    return VirtualAlloc(want, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) == want;
}
#else
struct ImageFile {
    int fd;
    explicit ImageFile(const std::filesystem::path &path) : fd(::open(path.c_str(), O_RDONLY | O_CLOEXEC)) {}
    ~ImageFile() { if (fd >= 0) ::close(fd); }
    bool map(std::uint64_t at, std::uint64_t offset, std::uint64_t size, bool code) const
    {
        void *want = reinterpret_cast<void *>(at);
        return ::mmap(want, size, PROT_READ | (code ? PROT_EXEC : 0), MAP_PRIVATE | MAP_FIXED_NOREPLACE, fd,
                      static_cast<off_t>(offset)) == want;
    }
};

bool map_data(std::uint64_t at, std::uint64_t size)
{
    void *want = reinterpret_cast<void *>(at);
    return ::mmap(want, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == want;
}
#endif

GT_GUEST_ABI std::uint32_t host_code_to_guest(std::uint32_t code) { return gt_native_code_to_guest(code); }
GT_GUEST_ABI std::uint32_t host_dot(const std::uint32_t *a, const std::uint32_t *b) { return gt_vfpu_c_dot(a, b); }
GT_GUEST_ABI void host_sincos(std::uint32_t x, std::uint32_t *s, std::uint32_t *c) { gt_vfpu_c_sincos(x, s, c); }
GT_GUEST_ABI std::uint32_t host_exp2(std::uint32_t x) { return gt_vfpu_c_exp2(x); }
GT_GUEST_ABI std::uint32_t host_rcp(std::uint32_t x) { return gt_vfpu_c_rcp(x); }
GT_GUEST_ABI std::uint32_t host_rsq(std::uint32_t x) { return gt_vfpu_c_rsq(x); }
GT_GUEST_ABI std::uint32_t host_sqrt(std::uint32_t x) { return gt_vfpu_c_sqrt(x); }

} // namespace

std::filesystem::path game_image_beside_program()
{
#ifdef _WIN32
    std::wstring program(32768u, L'\0');
    program.resize(GetModuleFileNameW(nullptr, program.data(), static_cast<DWORD>(program.size())));
#else
    const std::filesystem::path program = std::filesystem::read_symlink("/proc/self/exe");
#endif
    std::filesystem::path beside = std::filesystem::path(program).parent_path() / "gt_game.bin";
    return std::filesystem::exists(beside) ? beside : std::filesystem::path{};
}

const GtGameImage &load_game_image(const std::filesystem::path &path)
{
    const auto fail = [&](const char *why) { throw psprecomp::Error("game image " + path.string() + ": " + why); };
    std::ifstream in(path, std::ios::binary);
    Header h{};
    in.read(reinterpret_cast<char *>(&h), sizeof h);
    if (!in || std::memcmp(h.ident, "\177ELF\2\1", 6) != 0 || h.type != 2u || h.machine != 62u || h.phentsize != sizeof(Segment))
        fail("not a static x86-64 ELF file");
    std::vector<Segment> segments(h.phnum);
    in.seekg(static_cast<std::streamoff>(h.phoff));
    in.read(reinterpret_cast<char *>(segments.data()), static_cast<std::streamsize>(h.phnum * sizeof(Segment)));
    if (!in) fail("cut short");
    std::erase_if(segments, [](const Segment &s) { return s.type != kLoad; });
    const std::uint64_t file_size = std::filesystem::file_size(path);
    const ImageFile file(path);
    std::uint64_t end = GT_GAME_IMAGE_BASE; // of what is mapped, in whole granules
    for (const Segment &s : segments) {
        if (s.offset > file_size || s.filesz > file_size - s.offset || s.filesz > s.memsz || s.vaddr % kGranule != s.offset % kGranule ||
            s.vaddr > kEnd || s.memsz > kEnd - s.vaddr)
            fail("bad segment");
        const std::uint64_t skip = s.vaddr % kGranule, at = s.vaddr - skip;
        if (at < end) fail("bad segment");
        const bool mapped = (s.flags & kWrite) != 0u ? map_data(at, skip + s.memsz)
                                                     : s.memsz == s.filesz && file.map(at, s.offset - skip, skip + s.memsz, (s.flags & kExecute) != 0u);
        if (!mapped)
            fail("its addresses are in use by another program that loads itself into this one, or the file is locked");
        if ((s.flags & kWrite) != 0u) {
            in.seekg(static_cast<std::streamoff>(s.offset));
            in.read(reinterpret_cast<char *>(s.vaddr), static_cast<std::streamsize>(s.filesz));
            if (!in) fail("cut short");
        }
        end = (s.vaddr + s.memsz + kGranule - 1u) & ~(kGranule - 1u);
    }
    if (h.entry < GT_GAME_IMAGE_BASE || h.entry > end || end - h.entry < sizeof(GtGameImage)) fail("no entry");
    const auto &image = *reinterpret_cast<const GtGameImage *>(h.entry);
    if (image.magic != GT_GAME_IMAGE_MAGIC) fail("built for another version of this program");
    *image.host = GtGameHost{&gt_native_import_call, &gt_native_poll, &gt_native_trap, &gt_native_k0, &gt_native_sp,
                             &host_code_to_guest, &host_dot, &host_sincos, &host_exp2, &host_rcp, &host_rsq, &host_sqrt,
                             reinterpret_cast<const void *>(&gt_recomp_entry),
                             &pc_native_call, &pc_module_created, &pc_fog_scale, &pc_race_pad, &pc_menu_input,
                             &script_fault, &race_hook, &garage_call, &script_number, &volume_file, &menu_key, &script_memory, &record_hook_bridge};
    use_image_natives(image.pc_natives);
    gt::mod::host_off_bits(image.mods_off);
    return image;
}

} // namespace gt::native
