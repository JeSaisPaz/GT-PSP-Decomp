/* GT PSP EBOOT 0x0035e804 - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035e804(Arg0Object_c7572b *value, u32 value2, s32 value3, Arg3Object_9266ff *value4, s32 value5, float fvalue6, float fvalue7, float fvalue8, float fvalue9)
{
  u32 result;
  (void) value2;
  if ((value5 == value3) && (value->s32_4 == value4->s32_4))
  {
    return 6;
  }
  result = GT_LOAD_FN(Vcall_0035e804_1, GT_LOAD_P(Vtable_0035e804_obj1, ((LocalView_p2_b13_00_0035e804_obj1 *) GT_LOAD_P(void, value->voidptr_8))->ptr_0)->ptr_20)(GT_LOAD_P(void, value->voidptr_8), value2, value3, gt_u32_from_ptr(value4), value5, value, fvalue6, fvalue7, fvalue8, fvalue9);
  return result;
}
