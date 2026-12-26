/* GT PSP EBOOT 0x00214874 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00214874(Arg0Object_8d9faf *value)
{
  s32 state;
  u64 result;
  result = sceKernelGetSystemTimeWide_0032a05c();
  state = (s32) (((u64) result) >> 0x20);
  if ((state < value->s32_284) || ((value->s32_284 == state) && (((u32) result) < value->u32_280)))
  {
    GT_STORE_P(value->ptr_6c , ((void *) value) + 0x260);
    value->s16_262 = (s16) value->u32_288;
    value->s16_264 = (s16) value->u32_28c;
  }
  FUN_0031da4c(value, gt_u32_from_ptr(((void *) value) + 0x260), (u32) result, (u32) (result >> 32), 0, 0.0f);
  return;
}
