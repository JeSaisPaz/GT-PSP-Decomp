/* 0x00326680: verify and descramble a container in place. */
#include "../../../../rewrite/save/save.h"

s32 save_container_read(void *buf_, u32 length, u32 key, u32 flag, float scale1, float scale2)
{
    u8 *buf = (u8 *)buf_;
    u32 *w = (u32 *)buf_;
    GtMtState mt;
    u32 payload_len = length - 8;
    u32 crc_key, time, lcg, expected_crc, crc;

    save_header_word_swap(buf + 4, length, buf, 4, scale2);

    if ((u8)flag != 0) {
        save_mt_seed(&mt, key ^ GT_BSWAP32(w[0]));
        FUN_00326634(buf + 4, length - 4, &mt, 0, 0);
    }

    save_header_word_swap(buf + 4, length - 4, buf + 4, 4, scale1);
    (void)0;

    crc_key = GT_BSWAP32(w[1]);
    time = GT_BSWAP32(w[0]);
    lcg = crc_key ^ time;
    save_mt_seed(&mt, crc_key + time);
    save_scramble_decrypt(buf + 8, payload_len, &mt, &lcg);

    expected_crc = key ^ GT_BSWAP32(w[1]);
    w[1] = GT_BSWAP32(expected_crc);
    crc = save_crc32(0, buf + 8, payload_len);
    return (crc == GT_BSWAP32(w[1])) ? (s32)payload_len : -1;
}
