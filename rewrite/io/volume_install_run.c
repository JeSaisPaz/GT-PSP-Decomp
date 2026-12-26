/* GT PSP EBOOT 0x00310188 - [vslot 0xC0] install: copy GT.VOL's data area to CONTENTS.DAT through
 * the libsuppreacc savedata session (128 KiB per write), then write CONTENTS.CNF (install record,
 * S-box XOR at offset 0, XOR chain from 0xCC).  Stops on cancel (error 1), a Memory Stick change
 * or short read (2), or a savedata error (volume_install_status).  Returns 1 on success. */
#include "gtvol.h"

u32 volume_install_run(GtVol *vol)
{
    const char *user;
    u8 *buf;
    u64 remaining;
    u64 written;
    s32 generation;
    s32 fd;
    s32 r;
    u32 n;
    s32 got;
    u8 *p;
    u8 prev;
    u8 cur;
    s32 i;

    user = gt_param_string(s_SaveDataUserIdForGameInstall_004b0ba0, 0);
    scesupPreAcc_0x7ada3927(user);
    r = scesupPreAcc_0x2ec3f4d9(user);
    if (r != 0) {
        vol->install_error = volume_install_status(r);
        return 0;
    }
    remaining = volume_install_size(vol);
    buf = gt_memalign(0x40, 0x20000);
    generation = gt_ms_generation();
    fd = gt_io_open(vol->vol_path, PSP_O_RDONLY | 0x4000, 0);
    if (fd < 0) {
        vol->install_error = 2;
    } else {
        if (gt_io_lseek(fd, vol->data_offset, PSP_SEEK_SET) != vol->data_offset) {
            vol->install_error = 2;
            scesupPreAcc_0xa0eaf444();
            goto close;
        }
        written = 0;
        do {
            n = 0x20000;
            if (vol->install_cancel != 0) {
                vol->install_error = 1;
                scesupPreAcc_0xa0eaf444();
                goto close;
            }
            if (gt_ms_generation() != generation) {
                vol->install_error = 2;
                scesupPreAcc_0xa0eaf444();
                goto close;
            }
            if (remaining <= 0x20000)
                n = (u32)remaining;
            got = gt_io_read(fd, buf, n);
            if ((u32)got != n) {
                vol->install_error = 2;
                scesupPreAcc_0xa0eaf444();
                goto close;
            }
            r = scesupPreAcc_0xb03ff882("CONTENTS.DAT");
            remaining -= n;
            written += n;
            if (r != got) {
                vol->install_error = volume_install_status(r);
                scesupPreAcc_0xa0eaf444();
                goto close;
            }
            vol->install_done += n;
        } while (remaining != 0);
        r = scesupPreAcc_0x110e318b();
        if (r != 0)
            vol->install_error = volume_install_status(r);
close:
        gt_io_close(fd);
    }
    gt_free_raw(buf);
    if (vol->install_error != 0)
        return vol->install_error == 0;

    if (volume_make_install_record(gtvol_install_record_00543500, GT_LOAD_FN(GtFn_GtVolVtbl_get_serial, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->get_serial)(vol)) == 0) {
        vol->install_error = 2;
        return 0;
    }
    p = (u8 *)gtvol_install_record_00543500;
    volume_decrypt_data(0, p, 0x40);
    prev = 0xCC;
    for (i = 0; i < 0x40; i++) {
        cur = p[i];
        p[i] = cur ^ prev;
        prev = cur;
    }
    r = scesupPreAcc_0x2ec3f4d9(user);
    if (r == 0) {
        r = scesupPreAcc_0xad639111("CONTENTS.CNF", gtvol_install_record_00543500, 0x40);
        if (r != 0x40) {
            vol->install_error = volume_install_status(r);
            scesupPreAcc_0xa0eaf444();
            return vol->install_error == 0;
        }
        r = scesupPreAcc_0x110e318b();
        if (r == 0)
            return vol->install_error == 0;
    }
    vol->install_error = volume_install_status(r);
    return vol->install_error == 0;
}
