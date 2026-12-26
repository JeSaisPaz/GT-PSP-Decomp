/* GT PSP EBOOT 0x0035147c - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_0035147c(u32 value, s32 value2, u32 value3, s32 value4)
{
  gen_callee_00355118(gen_arru8_00568e00, 0xbfd);
  gen_callee_003513f8(gen_arru8_00568e00, (value & 0xffff) | (value2 << 0x10), (value3 & 0xffff) | (value4 << 0x10));
  return;
}
