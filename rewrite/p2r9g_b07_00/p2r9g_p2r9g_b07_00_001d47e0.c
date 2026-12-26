/* GT PSP EBOOT 0x001d47e0 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001d47e0(float fvalue, Arg1Object_d419bb *object2, u32 value3, u32 value4)
{
  (void) value3;
  (void) value4;
  LocalView_p2r9g_b07_00_001d47e0_tmp2 *object_ptr;
  float value_f;
  float scale_f;
  s32 count;
  s32 index;
  if (0.0f <= fvalue)
  {
    scale_f = object2->f32_9c;
    if (0.0f < scale_f)
    {
      value_f = FUN_888e_001d43f4(object2);
      FUN_001d442c(GenMulF(fvalue, GenDivF(value_f, scale_f)), object2, value3, value4);
      scale_f = FUN_001d4410(object2);
      FUN_001d444c(GenMulF(fvalue, GenDivF(scale_f, object2->f32_9c)), object2, 0, 0);
      count = (s32) GT_LOAD_FN(Vcall_001d47e0_1, GT_LOAD_P(Vtable_001d47e0_object2, object2->ptr_0)->ptr_1c8)(object2);
      for (index = 0; index < count; index++)
      {
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d47e0_2, GT_LOAD_P(Vtable_001d47e0_object2, object2->ptr_0)->ptr_1d4)(object2, (void *) ((__INTPTR_TYPE__) index)));
        object_ptr->f32_c = GenMulF(fvalue, GenDivF(object_ptr->f32_c, object2->f32_9c));
        object_ptr->f32_10 = GenMulF(fvalue, GenDivF(object_ptr->f32_10, object2->f32_9c));
        object_ptr->f32_14 = GenMulF(fvalue, GenDivF(object_ptr->f32_14, object2->f32_9c));
      }
    }
    else
    {
      FUN_001d442c(0.0f, object2, value3, value4);
      FUN_001d444c(0.0f, object2, 0, 0);
      scale_f = GenDivF(fvalue, (float) ((s32) GT_LOAD_FN(Vcall_001d47e0_1, GT_LOAD_P(Vtable_001d47e0_object2, object2->ptr_0)->ptr_1c8)(object2)));
      count = (s32) GT_LOAD_FN(Vcall_001d47e0_1, GT_LOAD_P(Vtable_001d47e0_object2, object2->ptr_0)->ptr_1c8)(object2);
      for (index = 0; index < count; index++)
      {
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d47e0_2, GT_LOAD_P(Vtable_001d47e0_object2, object2->ptr_0)->ptr_1d4)(object2, (void *) ((__INTPTR_TYPE__) index)));
        object_ptr->f32_14 = scale_f;
        object_ptr->f32_c = GenBitsF32((u32) 0);
        object_ptr->f32_10 = GenBitsF32((u32) 0);
      }
    }
    object2->f32_9c = fvalue;
  }
  return;
}
