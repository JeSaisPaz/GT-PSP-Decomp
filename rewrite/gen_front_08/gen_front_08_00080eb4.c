/* GT PSP EBOOT 0x00080eb4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080eb4(GenObj_front_08_arg0_33ae5d *value, u32 value2)
{
  value->f_78 = (value->f_78 & 0xfffff000) | (value2 & 0xfff);
  if (GT_LOAD_P(u32, value->f_44) == 0)
  {
    return;
  }
  gen_callee_9f27ce_002f4ff0(GT_LOAD_P(u32, value->f_44), ((s32) (value2 << 0x14)) >> 0x14);
  return;
}
