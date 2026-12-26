/* GT PSP EBOOT 0x003fbcb0 - leaf helper */
#include "g2m_b15.h"
u32 gen_g2m_b15_003fbcb0(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_00488b04[0];
  getter[1] = gen_tbl_00488b04[1];
  return FUN_003fbc10(value1, value2, value3, value4, getter);
}
