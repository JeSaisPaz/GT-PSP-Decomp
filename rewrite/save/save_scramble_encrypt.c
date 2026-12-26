/* 0x0044BF60: encrypt the container payload. */
#include "save.h"

void save_scramble_encrypt(void *p, u32 len, GtMtState *st, u32 *lcg_state)
{
    u32 *wp = (u32 *)p;
    u32 n = len;
    while (n > 3) {
        u32 mt = save_mt_next(st);
        u32 word = *wp;
        u32 lcg = save_lcg_next(lcg_state);
        u32 out = (mt ^ GT_BSWAP32(word)) - lcg;
        *wp = GT_BSWAP32(out);
        wp++;
        n -= 4;
    }
    if (n != 0) {
        u8 *bp = (u8 *)wp;
        u8 *end = bp + n;
        u8 old = *bp;
        do {
            u8 mt = (u8)save_mt_next(st);
            u8 lcg = (u8)save_lcg_next(lcg_state);
            *bp = (u8)((old ^ mt) - lcg);
            bp++;
            if (bp == end)
                break;
            old = *bp;
        } while (1);
    }
}
