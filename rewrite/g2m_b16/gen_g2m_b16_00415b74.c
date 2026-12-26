/* GT PSP EBOOT 0x00415b74 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00415b74(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_0048a618[0];
  getter[1] = gen_tbl_0048a618[1];
  return FUN_00415a58(value1, value2, value3, value4, getter);
}
