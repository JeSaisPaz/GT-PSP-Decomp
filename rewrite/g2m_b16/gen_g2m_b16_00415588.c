/* GT PSP EBOOT 0x00415588 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00415588(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_0048a580[0];
  getter[1] = gen_tbl_0048a580[1];
  FUN_004154b8(value1, value2, value3, value4, getter);
}
