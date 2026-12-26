/* GT PSP EBOOT 0x000ec794 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_000ec794(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    GenStoreLE(gen_arru8_004d9650, 2, 2, (u64) 0xf401);
    gen_u8_004d966a = 0x6400;
    gen_u16_004d96b6 = 64000;
    gen_u16_004d96d8 = 0;
    GenStoreLE(gen_arru8_004d9654, 2, 2, (u64) 0);
    gen_u16_004d965c = 0;
    gen_u16_004d965e = 0x6400;
    GenStoreLE(gen_tbl_004d9660, 2, 2, (u64) 0);
    gen_u16_004d9664 = 0x6400;
    gen_u16_004d9668 = 0;
    gen_u16_004d96be = 0;
    gen_u16_004d96c0 = 0;
    gen_u16_004d96c4 = 0;
    gen_u16_004d96c6 = 0;
    gen_u16_004d96cc = 0;
    gen_u16_004d96d2 = 0;
    gen_u16_004d96d4 = 0;
    gen_u16_004d96d6 = 0;
  }
  return;
}
