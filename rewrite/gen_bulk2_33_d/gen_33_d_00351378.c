/* GT PSP EBOOT 0x00351378 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_00351378(u32 value, s32 value2, u32 value3, s32 value4, u32 value5, s32 value6, u32 value7, s32 value8)
{
  gen_callee_00355118(gen_arru8_00568e00, 0xbfd);
  gen_callee_003512ec(gen_arru8_00568e00, (value & 0xffff) | (value2 << 0x10), (value3 & 0xffff) | (value4 << 0x10), (value5 & 0xffff) | (value6 << 0x10), (value7 & 0xffff) | (value8 << 0x10));
  return;
}
