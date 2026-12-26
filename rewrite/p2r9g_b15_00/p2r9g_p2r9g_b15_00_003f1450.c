/* GT PSP EBOOT 0x003f1450 - leaf helper */
#include "p2r9g_b15_00.h"
#include "../include/gt_fpu.h"
s32 p2r9g_p2r9g_b15_00_003f1450(Arg0Object_311d3c *object, u32 *object2, Arg2Object_70d363 *value3)
{
  s32 word;
  float value_f;
  LocalView_p2r9g_b15_00_003f1450_ptr *object_ptr;
  s32 offset;
  s32 delta;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  delta = object->s32_0;
  word = ((s32) ((__INTPTR_TYPE__) object2)) - delta;
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if ((object_ptr == GT_LOAD_P(void, object->voidptr_8)) || (((void *) object_ptr) != object2))
  {
    fn_str_vector_m_insert_aux_5c0f_003f1120(object, object2, value3);
    delta = object->s32_0;
  }
  else
  {
    offset = 0;
    if (object_ptr != 0)
    {
      ratio_f = value3->f32_c;
      scale_f = value3->f32_10;
      value_f = GenBitsF32((u32) value3->u32_8);
      weight_f = value3->f32_14;
      factor_f = value3->f32_18;
      delta_f = value3->f32_1c;
      object_ptr->u32_4 = value3->u32_4;
      object_ptr->u32_8 = gt_fpu_bits(value_f);
      object_ptr->f32_c = ratio_f;
      object_ptr->f32_10 = scale_f;
      object_ptr->f32_14 = weight_f;
      object_ptr->f32_18 = factor_f;
      object_ptr->f32_1c = delta_f;
      scale_f = value3->f32_24;
      value_f = value3->f32_20;
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004ca6e0);
      object_ptr->f32_24 = scale_f;
      object_ptr->f32_20 = value_f;
      offset = object->s32_4;
      delta = object->s32_0;
    }
    object->s32_4 = offset + 0x28;
  }
  return delta + ((word >> 3) * 8);
}
