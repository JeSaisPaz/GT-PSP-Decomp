/* GT PSP EBOOT 0x00115114 - leaf helper */
#include "p2r9g_b04_00.h"
float p2r9g_p2r9g_b04_00_00115114(float fvalue, Arg1Object_da774a *value2, void *value3)
{
  LocalView_p2r9g_b04_00_00115114_tmp *object_ptr;
  LocalView_p2r9g_b04_00_00115114_tmp2 *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  s32 result;
  if (((s32) (__INTPTR_TYPE__) value3) < (-1))
  {
    value3 = (void *) ((__INTPTR_TYPE__) (-1));
  }
  result = FUN_656a_00103aa0(value2->u32_1f8);
  if (((s32) (__INTPTR_TYPE__) result) < ((s32) (__INTPTR_TYPE__) value3))
  {
    object_ptr = (void *) FUN_00103aa0(value2->u32_1f8);
    value3 = (void *) ((__INTPTR_TYPE__) GenSrem((s32) ((__INTPTR_TYPE__) value3), (s32) ((__INTPTR_TYPE__) (((void *) object_ptr) + 1))));
  }
  item_ptr = (void *) GT_LOAD_P(void, value2->voidptr_1f8);
  value_f = item_ptr->f32_14;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00115114_tmp, item_ptr->ptr_24);
  scale_f = GenAddF(GenMulF((float) ((__INTPTR_TYPE__) value3), value_f), fvalue);
  if (object_ptr->f32_4 <= scale_f)
  {
    if (scale_f <= item_ptr->f32_18)
    {
      return scale_f;
    }
    scale_f = object_ptr->f32_4;
  }
  else
  {
    scale_f = object_ptr->f32_4;
  }
  ratio_f = GenSubF(fvalue, value_f);
  if (fvalue <= GenAddF(value_f, scale_f))
  {
    ratio_f = fvalue;
  }
  return ratio_f;
}
