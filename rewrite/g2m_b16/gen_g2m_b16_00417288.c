/* GT PSP EBOOT 0x00417288 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00417288(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_0048a730[0];
  getter[1] = gen_tbl_0048a730[1];
  return FUN_0041707c(value1, value2, value3, value4, getter);
}
