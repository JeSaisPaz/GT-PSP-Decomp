#include "hle/hle.hpp"
#include "hle/ms_devctl.hpp"
namespace gt::hle {
void register_iofilemgr(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // ---------- HLE: IO ----------
        reg("IoFileMgrForUser", 0x109F50BCu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string path = rt.memory().read_c_string(ctx.gpr[4], 512u);
            const int flags = static_cast<int>(ctx.gpr[5]);
            const int mode = static_cast<int>(ctx.gpr[6]);
            if (g_path_log) { g_path_log << "open " << path << "\n"; g_path_log.flush(); }
            log_line("[io] open \"" + path + "\" flags=" + hex32(ctx.gpr[5]) + " mode=" + hex32(ctx.gpr[6]));
            if (!g_vfs_ready) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrENODEV)); return; }
            const int vfd = g_vfs.open(path, flags, mode);
            if (vfd < 0) {
                log_line("[io] open FAILED \"" + path + "\" -> " + hex32(static_cast<std::uint32_t>(vfd)));
                ctx.set_gpr(2, static_cast<std::uint32_t>(vfd));
                return;
            }
            std::int32_t psp_fd = 3;
            while (g_psp_io.fds.find(psp_fd) != g_psp_io.fds.end() ||
                   g_psp_io.dirs.find(psp_fd) != g_psp_io.dirs.end())
                ++psp_fd;
            g_psp_io.fds.emplace(psp_fd, vfd);
            (void)alloc_kernel_uid();
            ctx.set_gpr(2, static_cast<std::uint32_t>(psp_fd));
        });
        reg("IoFileMgrForUser", 0x810C4BC3u, [](Runtime &, AllegrexContext &ctx) {
            const std::int32_t psp_fd = static_cast<std::int32_t>(ctx.gpr[4]);
            if (const auto it = g_psp_io.fds.find(psp_fd); it != g_psp_io.fds.end()) {
                const int rc = g_vfs.close(it->second);
                g_psp_io.fds.erase(it);
                ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
                return;
            }
            if (const auto it = g_psp_io.dirs.find(psp_fd); it != g_psp_io.dirs.end()) {
                const int rc = g_vfs.dclose(it->second);
                g_psp_io.dirs.erase(it);
                ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
                return;
            }
            ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF));
        });
        reg("IoFileMgrForUser", 0x6A638D83u, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::uint32_t dst = ctx.gpr[5];
            const std::uint32_t size = ctx.gpr[6];
            if (size == 0u) { ctx.set_gpr(2, 0u); return; }
            void *ptr = rt.memory().raw_pointer(dst, size);
            if (ptr == nullptr) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            const std::int64_t got = g_vfs.read(vfd, ptr, size);
            if (got < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::int32_t>(got))); return; }
            // PPSSPP models a sync read as an asynchronous I/O wait: the
            // caller blocks until a deferred completion event and other ready
            // threads run meanwhile. Without this scheduling point the game's
            // I/O worker outruns the waiter and takes a different sync path.
            if (size > 0u && !g_clock_stands && !g_interrupts_suspended && !in_vblank_interrupt()) {
                // Own delay model (PSP disc latency ~ floor + byte time);
                // reference trace: 9982-byte read waits ~104 us (64 us + 4 ns/B).
                const std::uint64_t delay_ns = 64000ull + static_cast<std::uint64_t>(size) * 4ull;
                if (delay_current_thread_ns(rt, ctx, delay_ns, static_cast<std::uint32_t>(got))) return;
            }
            ctx.set_gpr(2, static_cast<std::uint32_t>(got));
        });
        reg("IoFileMgrForUser", 0x42EC03ACu, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::uint32_t src = ctx.gpr[5];
            const std::uint32_t size = ctx.gpr[6];
            if (size == 0u) { ctx.set_gpr(2, 0u); return; }
            const std::uint8_t *ptr = rt.memory().raw_pointer(src, size);
            if (ptr == nullptr) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            const std::int64_t wrote = g_vfs.write(vfd, ptr, size);
            if (wrote < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::int32_t>(wrote))); return; }
            ctx.set_gpr(2, static_cast<std::uint32_t>(wrote));
        });
        reg("IoFileMgrForUser", 0x27EB27B8u, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF));
                ctx.set_gpr(3, 0xFFFFFFFFu);
                return;
            }
            const std::uint64_t off_u = (static_cast<std::uint64_t>(ctx.gpr[7]) << 32u) |
                                        static_cast<std::uint64_t>(ctx.gpr[6]);
            const std::int64_t offset = static_cast<std::int64_t>(off_u);
            const int whence = static_cast<int>(ctx.gpr[8]);
            const std::int64_t pos = g_vfs.lseek(vfd, offset, whence);
            log_line("[io] lseek fd=" + std::to_string(static_cast<std::int32_t>(ctx.gpr[4])) +
                     " off=" + std::to_string(offset) + " whence=" + std::to_string(whence) +
                     " -> " + std::to_string(pos) + " ra=" + hex32(ctx.gpr[31]));
            ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::uint64_t>(pos) & 0xFFFFFFFFull));
            ctx.set_gpr(3, static_cast<std::uint32_t>(static_cast<std::uint64_t>(pos) >> 32u));
            // PPSSPP calls hleReSchedule after a successful seek: only a
            // strictly better-priority ready thread preempts the caller.
            preempt_current_if_better(rt, ctx, "io seek");
        });
        reg("IoFileMgrForUser", 0x68963324u, [](Runtime &rt, AllegrexContext &ctx) {
            const int vfd = psp_find_vfs_fd(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::int32_t offset = static_cast<std::int32_t>(ctx.gpr[5]);
            const int whence = static_cast<int>(ctx.gpr[6]);
            const std::int64_t pos = g_vfs.lseek(vfd, offset, whence);
            ctx.set_gpr(2, static_cast<std::uint32_t>(static_cast<std::uint64_t>(pos) & 0xFFFFFFFFull));
            preempt_current_if_better(rt, ctx, "io seek32");
        });
        reg("IoFileMgrForUser", 0xACE946E8u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string path = rt.memory().read_c_string(ctx.gpr[4], 512u);
            const std::uint32_t stat_addr = ctx.gpr[5];
            if (stat_addr == 0u || !rt.memory().contains(stat_addr, 0x58u)) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            gt::vfs::Stat st{};
            const int rc = g_vfs.getstat(path, &st);
            if (rc != 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(rc)); return; }
            rt.memory().zero(stat_addr, 0x58u);
            psp_store_stat(rt, stat_addr, st);
            ctx.set_gpr(2, 0u);
        });
        reg("IoFileMgrForUser", 0xB29DDF9Cu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string path = rt.memory().read_c_string(ctx.gpr[4], 512u);
            log_line("[io] dopen \"" + path + "\"");
            if (g_path_log) { g_path_log << "dopen " << path << "\n"; g_path_log.flush(); }
            if (!g_vfs_ready) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrENODEV)); return; }
            const int vdfd = g_vfs.dopen(path);
            if (vdfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(vdfd)); return; }
            std::int32_t psp_fd = 3;
            while (g_psp_io.fds.find(psp_fd) != g_psp_io.fds.end() ||
                   g_psp_io.dirs.find(psp_fd) != g_psp_io.dirs.end())
                ++psp_fd;
            g_psp_io.dirs.emplace(psp_fd, vdfd);
            (void)alloc_kernel_uid();
            ctx.set_gpr(2, static_cast<std::uint32_t>(psp_fd));
        });
        reg("IoFileMgrForUser", 0xE3EB004Cu, [](Runtime &rt, AllegrexContext &ctx) {
            const int vdfd = psp_find_vfs_dir(static_cast<std::int32_t>(ctx.gpr[4]));
            if (vdfd < 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF)); return; }
            const std::uint32_t out = ctx.gpr[5];
            if (out == 0u || !rt.memory().contains(out, 0x160u)) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEFAULT));
                return;
            }
            gt::vfs::DirEntry entry{};
            const int rc = g_vfs.dread(vdfd, &entry);
            if (rc <= 0) { ctx.set_gpr(2, static_cast<std::uint32_t>(rc)); return; }
            std::vector<std::uint8_t> buf(0x160u, 0u);
            std::memcpy(buf.data(), &entry.d_stat, sizeof(gt::vfs::Stat));
            std::memcpy(buf.data() + 0x58u, entry.d_name, 255u);
            buf[0x58u + 255u] = 0u;
            rt.memory().copy_in(out, buf);
            ctx.set_gpr(2, 1u);
        });
        reg("IoFileMgrForUser", 0xEB092469u, [](Runtime &, AllegrexContext &ctx) {
            const std::int32_t psp_fd = static_cast<std::int32_t>(ctx.gpr[4]);
            const auto it = g_psp_io.dirs.find(psp_fd);
            if (it == g_psp_io.dirs.end()) {
                ctx.set_gpr(2, static_cast<std::uint32_t>(gt::vfs::KErrEBADF));
                return;
            }
            const int rc = g_vfs.dclose(it->second);
            g_psp_io.dirs.erase(it);
            ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
        });
        reg("IoFileMgrForUser", 0x54F5FB11u, [](Runtime &rt, AllegrexContext &ctx) {
            // sceIoDevctl(dev, cmd, arg, argLen). PPSSPP v2.0: MScmRegisterMSInsertEjectCallback
            // (fatms0: 0x02415821) validates the callback UID word and notifies it
            // immediately with arg 1 (memory stick inserted/assigned).
            const std::uint32_t cmd = ctx.gpr[5];
            const std::uint32_t arg = ctx.gpr[6];
            const std::uint32_t arg_len = ctx.gpr[7];
            if (cmd == 0x02415821u) {
                if (arg == 0u || arg_len < 4u || !rt.memory().contains(arg, 4u)) {
                    ctx.set_gpr(2, 0x80010016u);
                    return;
                }
                const std::int32_t cbid = static_cast<std::int32_t>(rt.memory().load32(arg));
                auto it = g_callbacks.cbs.find(cbid);
                if (it == g_callbacks.cbs.end()) {
                    ctx.set_gpr(2, 0x80010016u);
                    return;
                }
                ++it->second.notify_count;
                it->second.notify_arg = 1u;
                ctx.set_gpr(2, 0u);
                return;
            }
            if (cmd == 0x02425818u) {
                ctx.set_gpr(2, ms_size_devctl(rt.memory(), arg, arg_len));
                return;
            }
            ctx.set_gpr(2, 0u);
        });
        reg("IoFileMgrForUser", 0x63632449u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("IoFileMgrForUser", 0xB293727Fu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });


}
}
