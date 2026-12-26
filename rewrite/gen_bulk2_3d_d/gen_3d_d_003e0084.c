/* GT PSP EBOOT 0x003e0084 - leaf helper */
#include "gen_bulk2_3d_d.h"

u32 gen_3d_d_003e0084(s32 value)
{
  gen_callee_003e0008(gt_ptr_from_u32(value));
  return gen_callee_00324dc4(value + 0xc);
}
