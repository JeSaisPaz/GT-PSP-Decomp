/* GT PSP EBOOT 0x001ba8c0 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001ba8c0(s32 value, u32 value2, u32 value3)
{
  s32 state;
  s32 status;
  state = FUN_001795d0(gt_ptr_from_u32((u32)value + 0x38), value2, gt_ptr_from_u32(value3));
  if ((state == 0) && ((status = FUN_460e_001795d0(gt_ptr_from_u32((u32)value + 0x22c), value2, gt_ptr_from_u32(value3)), status == 0)))
  {
    return 0;
  }
  return 1;
}
