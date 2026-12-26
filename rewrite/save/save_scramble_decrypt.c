/* 0x0044BE98: decrypt the container payload. */
#include "save.h"

void save_scramble_decrypt(void *p, u32 len, GtMtState *st, u32 *lcg_state)
{
    u32 *wp = (u32 *)p;
    u8 *bp = (u8 *)p;
    u32 n = len;
    while (n > 3) {
        u32 mt = save_mt_next(st);
        u32 lcg = save_lcg_next(lcg_state);
        u32 word = *wp;
        u32 out = mt ^ (lcg + GT_BSWAP32(word));
        *wp = GT_BSWAP32(out);
        wp++;
        n -= 4;
    }
    bp = (u8 *)wp;
    while (n != 0) {
        u8 mt = (u8)save_mt_next(st);
        u8 lcg = (u8)save_lcg_next(lcg_state);
        *bp = (u8)((lcg + *bp) ^ mt);
        bp++;
        n--;
    }
}
