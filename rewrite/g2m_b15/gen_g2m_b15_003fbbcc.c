/* GT PSP EBOOT 0x003fbbcc - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003fbbcc(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 getter[2];
  getter[0] = gen_tbl_00488aec[0];
  getter[1] = gen_tbl_00488aec[1];
  FUN_003fbafc(value1, value2, value3, value4, getter);
}
