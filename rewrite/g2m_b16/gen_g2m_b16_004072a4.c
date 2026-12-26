/* GT PSP EBOOT 0x004072a4 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_004072a4(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_004898e0[0];
  getter[1] = gen_tbl_004898e0[1];
  return FUN_00407204(value1, value2, value3, value4, getter);
}
