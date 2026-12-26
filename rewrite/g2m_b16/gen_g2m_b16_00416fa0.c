/* GT PSP EBOOT 0x00416fa0 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00416fa0(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_0048a6c0[0];
  getter[1] = gen_tbl_0048a6c0[1];
  FUN_00416e00(value1, value2, value3, value4, getter);
}
