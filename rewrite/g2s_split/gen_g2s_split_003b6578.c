/* GT PSP EBOOT 0x003b6578 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_003b6578(Arg0Object_2a4277 *object, u32 value2, Arg2Object_d48ab3 *value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  (void) value2;
  GT_LOAD_FN(Vcall_003b6578_1, GT_LOAD_P(Vtable_003b6578_object, object->ptr_0)->ptr_2c)(object, gt_ptr_from_u32(value2), value3, value4, gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  value3->u32_14 = 0;
  value3->u32_10 = 0;
  return 1;
}
