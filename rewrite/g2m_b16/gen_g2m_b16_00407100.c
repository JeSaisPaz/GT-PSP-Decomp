/* GT PSP EBOOT 0x00407100 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00407100(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_004898b8[0];
  getter[1] = gen_tbl_004898b8[1];
  return FUN_00407060(value1, value2, value3, value4, getter);
}
