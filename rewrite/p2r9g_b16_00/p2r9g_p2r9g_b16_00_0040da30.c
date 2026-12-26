/* GT PSP EBOOT 0x0040da30 - leaf helper */
#include "p2r9g_b16_00.h"
s32 p2r9g_p2r9g_b16_00_0040da30(Arg0Object_311d3c *object, u32 *object2, Arg2Object_afed93 *value3)
{
  s32 word;
  u32 value;
  u32 data_word;
  LocalView_p2r9g_b16_00_0040da30_ptr *object_ptr;
  s32 offset;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  delta = object->s32_0;
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  word = ((s32) ((__INTPTR_TYPE__) object2)) - delta;
  if ((object_ptr == GT_LOAD_P(void, object->voidptr_8)) || (((void *) object_ptr) != object2))
  {
    fn_str_vector_m_insert_aux_0040d600(object, object2, value3);
    delta = object->s32_0;
  }
  else
  {
    offset = 0;
    if (object_ptr != 0)
    {
      value = value3->u32_4;
      scale_f = value3->f32_c;
      value_f = value3->f32_10;
      factor_f = value3->f32_14;
      ratio_f = value3->f32_18;
      weight_f = value3->f32_1c;
      data_word = value3->u32_8;
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbf88);
      object_ptr->u32_4 = value;
      object_ptr->u32_8 = data_word;
      object_ptr->f32_c = scale_f;
      object_ptr->f32_10 = value_f;
      object_ptr->f32_14 = factor_f;
      object_ptr->f32_18 = ratio_f;
      object_ptr->f32_1c = weight_f;
      FUN_6c6e_0016018c(((void *) object_ptr) + 0x20, ((void *) value3) + 0x20);
      object_ptr->u32_30 = value3->u32_30;
      FUN_6c6e_0016018c(((void *) object_ptr) + 0x40, ((void *) value3) + 0x40);
      object_ptr->u32_50 = value3->u32_50;
      offset = object->s32_4;
      delta = object->s32_0;
    }
    object->s32_4 = offset + 0x60;
  }
  return delta + ((word >> 5) * 0x20);
}
