/* GT PSP EBOOT 0x00183a74 - leaf helper */
#include "p2_b06_00.h"
s32 gen_p2_b06_00_00183a74(Arg0Object_cde8df *value, void *object2)
{
  u32 result;
  result = FUN_001828a8(gt_u32_from_ptr(value), object2);
  value->u32_34 = result;
  return result;
}
