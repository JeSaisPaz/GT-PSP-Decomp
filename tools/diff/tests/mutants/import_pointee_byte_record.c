/* GT PSP EBOOT 0x0030F6A8 - build the install record from CONTENTS.DAT's stat and the volume serial;
 * 0 when CONTENTS.DAT does not exist. */
#include "../../../../rewrite/io/gtvol.h"

u32 volume_make_install_record(GtVolInstallRecord *rec, u64 serial)
{
    GtIoStat st_100;
    GtPathBuf path_a8;
    char text_9c[0x80];
    const u8 *p;
    u32 crc;
    s32 i;

    GT_STORE_P(path_a8.buf , text_9c);
    path_a8.cap = sizeof text_9c;
    path_a8.len = 0;
    text_9c[0] = '\0';
    gt_path_append(volume_install_dir(&path_a8), "CONTENTS.DAT");
    GT_LOAD_P(char, path_a8.buf)[0] = 'X';
    if (sceIoGetstat(GT_LOAD_P(char, path_a8.buf), &st_100) < 0)
        return 0;
    gt_memset(rec, 0, sizeof *rec);
    rec->size_lo = st_100.size_lo;
    rec->ctime[0] = st_100.ctime[0];
    rec->ctime[1] = st_100.ctime[1];
    rec->size_hi = st_100.size_hi;
    rec->ctime[2] = st_100.ctime[2];
    rec->ctime[3] = st_100.ctime[3];
    rec->mtime[0] = st_100.mtime[0];
    rec->mtime[1] = st_100.mtime[1];
    rec->mtime[2] = st_100.mtime[2];
    rec->mtime[3] = st_100.mtime[3];
    rec->serial_lo = (u32)serial;
    rec->serial_hi = (u32)(serial >> 32);
    p = (const u8 *)rec;
    crc = 0;
    for (i = 0; i < 0x3C; i++)
        crc = gtvol_record_crc_004d3ec8[p[i] ^ (crc >> 24)] ^ (crc << 8);
    /* stored big-endian, so the CRC over all 0x40 bytes is 0 */
    rec->crc = (crc << 24) | (((crc >> 8) & 0xFF) << 16) | (((crc >> 16) & 0xFF) << 8) | (crc >> 24);
    return 1;
}
