/* GT PSP EBOOT 0x003fe440 - leaf helper */
#include "g2m_b15.h"
u32 gen_g2m_b15_003fe440(Arg0Object_a5acdf *value, Arg1Object_04eebc *object2, u32 value3, float fvalue4)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_003fe440_1, GT_LOAD_P(Vtable_003fe440_object2, object2->ptr_0)->ptr_114)(object2, object2, gt_ptr_from_u32(value3), fvalue4);
  return (u8) (state == value->s32_1c);
}
