/* GT PSP EBOOT 0x00203ce0 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00203ce0(Arg0Object_a4506d *value, Arg1Object_81caa8 *object2)
{
  Frame_00203ce0 frame;
  float value_f;
  float scale_f;
  if ((value->u32_1a0 & 1) != 0)
  {
    value_f = (float) FUN_001a4bf4(object2);
    FUN_001a4c0c(GenMulF(value_f, value_f), object2);
    if (((value->u32_1a0 & 8) != 0) && ((scale_f = (float) FUN_001a4bf4(object2), !((scale_f) < (1.0f)))))
    {
      GT_LOAD_FN(Vcall_00203ce0_1, GT_LOAD_P(Vtable_00203ce0_object2, object2->ptr_0)->ptr_150)(object2);
    }
    GT_LOAD_FN(Vcall_00203ce0_2, GT_LOAD_P(Vtable_00203ce0_object2, object2->ptr_0)->ptr_110)(object2, 1);
    FUN_0016018c(frame.slot_40, ((void *) value) + 0x130);
    frame.slot_30 = value->u32_140;
    frame.slot_34 = 0;
    FUN_002036b4(value->f32_120, value, object2, ((void *) value) + 0x130, frame.slot_40);
    GT_LOAD_FN(Vcall_00203ce0_1, GT_LOAD_P(Vtable_00203ce0_object2, object2->ptr_0)->ptr_114)(object2);
    if (((value->u32_1a0 & 8) != 0) && ((scale_f = (float) FUN_001a4bf4(object2), !((scale_f) < (1.0f)))))
    {
      GT_LOAD_FN(Vcall_00203ce0_1, GT_LOAD_P(Vtable_00203ce0_object2, object2->ptr_0)->ptr_154)(object2);
    }
    FUN_001a4c0c(value_f, object2);
  }
  return;
}
