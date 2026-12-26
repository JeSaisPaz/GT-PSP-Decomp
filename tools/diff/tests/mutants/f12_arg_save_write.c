/* 0x00326438: build a scrambled container in place. */
#include "../../../../rewrite/save/save.h"

void save_container_write(void *buf_, u32 payload_len, u32 key, u32 flag, float scale1, float scale2)
{
    u8 *buf = (u8 *)buf_;
    u32 *w = (u32 *)buf_;
    GtMtState mt;
    u32 crc_key = save_crc32(0, buf + 8, payload_len) ^ key;
    u32 time = save_time_seed();
    u32 lcg;

    w[1] = GT_BSWAP32(crc_key);
    w[0] = GT_BSWAP32(time);

    lcg = crc_key ^ time;
    save_mt_seed(&mt, crc_key + time);
    save_scramble_encrypt(buf + 8, payload_len, &mt, &lcg);

    save_header_word_swap(buf + 4, payload_len + 4, buf + 4, 4, scale1 + 1.0f);

    if ((u8)flag != 0) {
        save_mt_seed(&mt, key ^ GT_BSWAP32(w[0]));
        FUN_003263ec(buf + 4, payload_len + 4, &mt, 0, 0);
    }

    save_header_word_swap(buf, payload_len + 8, buf, 4, scale2);
}
