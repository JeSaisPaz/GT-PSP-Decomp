/* GT PSP EBOOT 0x003104F0 - is the Memory Stick install usable?  CONTENTS.INF must be >= 0x40 bytes
 * and CONTENTS.CNF (0x40 bytes: XOR chain from 0xCC, then S-box XOR at offset 0, CRC residue 0)
 * must match a fresh record: CONTENTS.DAT ctime, mtime, size, and this volume's serial. */
#include "gtvol.h"

u32 volume_install_verify(GtVol *vol)
{
    GtVolInstallRecord now_1c8;
    GtIoStat st_188;
    GtVolInstallRecord saved_100 __attribute__((aligned(64)));
    GtPathBuf path_b0;
    char text_a4[0x80];
    s32 status_1d0;
    u8 *p;
    u8 prev;
    u32 crc;
    u64 serial;
    s32 i;

    if (volume_make_install_record(&now_1c8, GT_LOAD_FN(GtFn_GtVolVtbl_get_serial, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->get_serial)(vol)) == 0)
        return 0;
    GT_STORE_P(path_b0.buf , text_a4);
    path_b0.cap = sizeof text_a4;
    path_b0.len = 0;
    text_a4[0] = '\0';
    gt_path_append(volume_install_dir(&path_b0), "CONTENTS.INF");
    if (sceIoGetstat(GT_LOAD_P(char, path_b0.buf), &st_188) != 0)
        return 0;
    if ((s32)st_188.size_hi < 1 && (st_188.size_hi != 0 || st_188.size_lo < 0x40))
        return 0;
    gt_path_append(volume_install_dir(&path_b0), "CONTENTS.CNF");
    if (gt_io_load_file(GT_LOAD_P(char, path_b0.buf), 0, 0, 0, &saved_100, sizeof saved_100, &status_1d0) != 0x40 ||
        status_1d0 < 0)
        return 0;
    p = (u8 *)&saved_100;
    prev = 0xCC;
    for (i = 0; i < 0x40; i++) {
        prev ^= p[i];
        p[i] = prev;
    }
    volume_decrypt_data(0, p, 0x40);
    crc = 0;
    for (i = 0; i < 0x40; i++)
        crc = gtvol_record_crc_004d3ec8[p[i] ^ (crc >> 24)] ^ (crc << 8);
    if (crc != 0)
        return 0;
    if (gt_memcmp(now_1c8.ctime, saved_100.ctime, sizeof now_1c8.ctime) != 0)
        return 0;
    if (gt_memcmp(now_1c8.mtime, saved_100.mtime, sizeof now_1c8.mtime) != 0)
        return 0;
    if (now_1c8.size_lo != saved_100.size_lo || now_1c8.size_hi != saved_100.size_hi)
        return 0;
    serial = GT_LOAD_FN(GtFn_GtVolVtbl_get_serial, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->get_serial)(vol);
    return (u32)serial == saved_100.serial_lo && (u32)(serial >> 32) == saved_100.serial_hi;
}
