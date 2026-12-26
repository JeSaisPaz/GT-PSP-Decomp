/* GT PSP EBOOT 0x00406fc4 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00406fc4(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_004898a0[0];
  getter[1] = gen_tbl_004898a0[1];
  return FUN_00406f24(value1, value2, value3, value4, getter);
}
