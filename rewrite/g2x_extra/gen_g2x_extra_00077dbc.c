/* GT PSP EBOOT 0x00077dbc - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_00077dbc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_u16_004def20 = 5;
    gen_u16_004def28 = 6;
    gen_u16_004def26 = 7;
    gen_u16_004def1c = 8;
    gen_u16_004def16 = 9;
    gen_u16_004def2a = 10;
    gen_u16_004def18 = 0xb;
    gen_u16_004def32 = 4;
    gen_u16_004def1a = 0xc;
    gen_u16_004def34 = 0xd;
    gen_u16_004def2c = 1;
    gen_u16_004def2e = 2;
    gen_u16_004def30 = 3;
    gen_u16_004def10 = 0;
    gen_u16_004def14 = 1;
    gen_u16_004def24 = 2;
    gen_u16_004def22 = 3;
    gen_u16_004def1e = 4;
    gen_u16_004def12 = 0;
  }
  return;
}
