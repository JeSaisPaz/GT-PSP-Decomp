/* GT PSP EBOOT 0x001659d8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001659d8(Arg0Object_b97bc6 *object, Arg1Object_c6cf58 *object2)
{
  s32 state;
  float value_f;
  if (((((object->s32_e0 & 0x10000U) != 0) && (((s8) object2->u8_120) != '\0')) && ((state = FUN_001a960c(object2), state != 0))) && ((value_f = (float) FUN_001a4bf4(object2), !((value_f) <= (0.0f)))))
  {
    state = FUN_001a51cc(object2);
    if (state == 1)
    {
      if ((object->s32_e0 & 0x8000U) != 0)
      {
        GT_LOAD_FN(Vcall_001659d8_1, GT_LOAD_P(Vtable_001659d8_object, object->ptr_0)->ptr_210)(object, object2);
        return;
      }
    }
    else
      if (state == 2)
    {
      GT_LOAD_FN(Vcall_001659d8_2, GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0)->ptr_11c)(object2);
      if ((object->s32_e0 & 0x2000U) == 0)
      {
        GT_LOAD_FN(Vcall_001659d8_2, GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0)->ptr_130)(object2);
        GT_LOAD_FN(Vcall_001659d8_1, GT_LOAD_P(Vtable_001659d8_object, object->ptr_0)->ptr_214)(object, object2);
        GT_LOAD_FN(Vcall_001659d8_2, GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0)->ptr_134)(object2);
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0);
      }
      else
      {
        GT_LOAD_FN(Vcall_001659d8_2, GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0)->ptr_128)(object2);
        GT_LOAD_FN(Vcall_001659d8_1, GT_LOAD_P(Vtable_001659d8_object, object->ptr_0)->ptr_218)(object, object2);
        GT_LOAD_FN(Vcall_001659d8_2, GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0)->ptr_12c)(object2);
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0);
      }
      GT_LOAD_FN(Vcall_001659d8_2, GT_LOAD_P(Vtable_001659d8_object2, object2->ptr_0)->ptr_120)(object2);
      return;
    }
  }
  return;
}
