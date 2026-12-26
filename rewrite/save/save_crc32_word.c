/* GT PSP EBOOT 0x00325E40 - one reflected CRC-32 byte step of 0x325E88 (value bytes consumed LSB first). */
#include "save.h"

u32 save_crc32_word(u32 value)
{
    u32 crc = 0;
    u32 i;
    for (i = 0; i < 4; i++) {
        crc = gt_save_crc_table_004d6288[(crc ^ value) & 0xFFu] ^ (crc >> 8);
        value >>= 8;
    }
    return crc;
}
