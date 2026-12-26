/* GT PSP EBOOT 0x004083c4 - leaf helper */
#include "gen_bulk2_3d_p.h"

u32 gen_3d_p_004083c4(u32 value, void *object2)
{
  gen_callee_001f6424(gt_ptr_from_u32(value), object2);
  return value;
}
