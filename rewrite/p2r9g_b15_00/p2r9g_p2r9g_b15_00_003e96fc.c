/* GT PSP EBOOT 0x003e96fc - leaf helper */
#include "p2r9g_b15_00.h"
s32 p2r9g_p2r9g_b15_00_003e96fc(Arg0Object_311d3c *object, u32 *object2, Arg2Object_cafcb8 *value3)
{
  s32 word;
  u32 value;
  LocalView_p2r9g_b15_00_003e96fc_ptr *object_ptr;
  s32 offset;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  delta = object->s32_0;
  word = ((s32) ((__INTPTR_TYPE__) object2)) - delta;
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if ((object_ptr == GT_LOAD_P(void, object->voidptr_8)) || (((void *) object2) != object_ptr))
  {
    fn_str_vector_m_insert_aux_0f9e_003e9390(object, object2, value3);
    delta = object->s32_0;
  }
  else
  {
    offset = 0;
    if (object_ptr != 0)
    {
      scale_f = value3->f32_c;
      value_f = value3->f32_10;
      value = value3->u32_8;
      factor_f = value3->f32_14;
      ratio_f = value3->f32_18;
      weight_f = value3->f32_1c;
      object_ptr->u32_4 = value3->u32_4;
      object_ptr->u32_8 = value;
      object_ptr->f32_c = scale_f;
      object_ptr->f32_10 = value_f;
      object_ptr->f32_14 = factor_f;
      object_ptr->f32_18 = ratio_f;
      object_ptr->f32_1c = weight_f;
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c9e00);
      object_ptr->f32_20 = value3->f32_20;
      object_ptr->f32_24 = value3->f32_24;
      object_ptr->f32_28 = value3->f32_28;
      object_ptr->f32_2c = value3->f32_2c;
      offset = object->s32_4;
      delta = object->s32_0;
    }
    object->s32_4 = offset + 0x30;
  }
  return delta + ((word >> 4) * 0x10);
}
