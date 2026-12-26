/* GT PSP EBOOT 0x0032ea74 - leaf helper */
#include "g2m_b12.h"
void *gen_g2m_b12_0032ea74(s32 value, u32 value2, u32 value3)
{
  if (value == 0x48)
  {
    return FUN_00378830(value2, gen_tbl_004b14b8, value3);
  }
  return FUN_0031d9a0(gt_ptr_from_u32(value), gt_ptr_from_u32(value2), value3);
}
