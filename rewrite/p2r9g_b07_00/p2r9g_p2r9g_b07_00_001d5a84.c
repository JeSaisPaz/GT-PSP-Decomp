/* GT PSP EBOOT 0x001d5a84 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001d5a84(Arg0Object_45f528 *object)
{
  u8 *aux_ptr;
  LocalView_p2r9g_b07_00_001d5a84_tmp2 *object_ptr;
  FnPtr_001d5a84_ptr word;
  float value_f;
  float scale_f;
  void *temp_ptr;
  object_ptr = 0;
  object->f32_94 = GenBitsF32((u32) 0);
  value_f = FUN_888e_001d43f4(object);
  object->f32_98 = value_f;
  temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d5a84_1, GT_LOAD_P(Vtable_001d5a84_object, object->ptr_0)->ptr_1c8)(object, 0));
  GT_STORE_P(object->ptr_a4 , 0);
  if (((u32) ((__UINTPTR_TYPE__) temp_ptr)) < 1)
  {
    label_1:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001d5a84_tmp2, object->ptr_a4);

  }
  else
  {
    do
    {
      scale_f = (float) object->f32_98;
      object->f32_94 = scale_f;
      word = (FnPtr_001d5a84_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d5a84_ptr, GT_LOAD_P(Vtable_001d5a84_object, object->ptr_0)->ptr_1d4));
      if (((s8) object->u8_8c) != '\0')
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d5a84_1, GT_LOAD_P(Vtable_001d5a84_object, object->ptr_0)->ptr_1c8)(object, object_ptr));
        object_ptr = (LocalView_p2r9g_b07_00_001d5a84_tmp2 *) ((__INTPTR_TYPE__) ((aux_ptr - ((u8 *) object_ptr)) + (-1)));
      }
      object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object, object_ptr));
      scale_f = GenAddF(scale_f, GenAddF(GenAddF(object_ptr->f32_c, object_ptr->f32_10), object_ptr->f32_14));
      object->f32_98 = scale_f;
      if (((float) object->f32_90) < scale_f)
        goto label_1;
      object_ptr = ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001d5a84_tmp2, object->ptr_a4)) + 1;
      GT_STORE_P(object->ptr_a4 , (void *) object_ptr);
    }
    while (((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) < ((s32) (__INTPTR_TYPE__) temp_ptr));
  }
  if (temp_ptr == object_ptr)
  {
    GT_STORE_P(object->ptr_a4 , (void *) (((void *) object_ptr) + (-1)));
  }
  return;
}
