/* GT PSP EBOOT 0x004056b0 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_004056b0(Arg0Object_a5acdf *value, Arg1Object_a0173f *object2, u32 value3, float fvalue4)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_004056b0_1, GT_LOAD_P(Vtable_004056b0_object2, object2->ptr_0)->ptr_114)(object2, object2, gt_ptr_from_u32(value3), fvalue4);
  return (u8) (state == value->s32_1c);
}
