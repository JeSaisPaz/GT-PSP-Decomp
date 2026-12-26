/* GT PSP EBOOT 0x00325E88 - IEEE CRC-32 over len bytes, init param, complemented result. */
#include "save.h"

u32 save_crc32(u32 init, const void *data, u32 len)
{
    const u8 *p = (const u8 *)data;
    u32 crc = ~init;
    while (len-- != 0) {
        crc = gt_save_crc_table_004d6288[(crc ^ *p++) & 0xFFu] ^ (crc >> 8);
    }
    return ~crc;
}
