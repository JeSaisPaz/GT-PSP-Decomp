/* GT PSP EBOOT 0x00114fb0 - leaf helper */
#include "p2r9g_b04_00.h"
float p2r9g_p2r9g_b04_00_00114fb0(float fvalue, Arg1Object_da774a *value2, u8 *value3)
{
  LocalView_p2r9g_b04_00_00114fb0_tmp *object_ptr;
  LocalView_p2r9g_b04_00_00114fb0_tmp2 *item_ptr;
  u8 *aux_ptr;
  s32 result;
  if (((s32) ((__UINTPTR_TYPE__) value3)) < 0)
  {
    value3 = 0;
  }
  aux_ptr = (void *) FUN_00103aa0(value2->u32_1f8);
  if (((s32) (__INTPTR_TYPE__) (((void *) aux_ptr) + 1)) < ((s32) (__INTPTR_TYPE__) ((void *) value3)))
  {
    value3 = ((u8 *) (((void *) aux_ptr) + GenSrem((s32) ((__INTPTR_TYPE__) ((LocalView_p2r9g_b04_00_00114fb0_tmp *) ((__INTPTR_TYPE__) ((value3 - aux_ptr) + 1)))), (s32) ((__INTPTR_TYPE__) aux_ptr)))) + (-1);
  }
  object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_1f8);
  fvalue = GenAddF(GenMulF((float) ((__INTPTR_TYPE__) value3), object_ptr->f32_14), fvalue);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_00114fb0_tmp2, object_ptr->ptr_24)->f32_4 <= fvalue)
  {
    if (fvalue <= object_ptr->f32_18)
    {
      return fvalue;
    }
  }
  else
    if (fvalue <= object_ptr->f32_18)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00114fb0_tmp2, object_ptr->ptr_24);
    goto label_1;
  }
  result = FUN_1ad3_00103aa0(value2->u32_1f8);
  object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_1f8);
  fvalue = GenSubF(fvalue, GenMulF(gt_fpu_cvt_s_w(result), object_ptr->f32_14));
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00114fb0_tmp2, object_ptr->ptr_24);
  label_1:
  if (fvalue < item_ptr->f32_4)
  {
    fvalue = GenAddF(fvalue, object_ptr->f32_14);
  }

  return fvalue;
}
