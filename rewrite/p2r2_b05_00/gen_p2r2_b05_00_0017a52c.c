/* GT PSP EBOOT 0x0017a52c - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_0017a52c(s32 value, u32 value2, u32 value3, u32 value4)
{
  (void) value4;
  s32 state;
  s32 status;
  state = FUN_001795d0(value + 0x38, value2, gt_ptr_from_u32(value3));
  if ((state == 0) && ((status = FUN_460e_001795d0(value + 0xf0, value2, value3), status == 0)))
  {
    return 0;
  }
  return 1;
}
