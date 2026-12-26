/* GT PSP EBOOT 0x00409458 - leaf helper */
#include "p2r9g_b16_00.h"
s32 p2r9g_p2r9g_b16_00_00409458(Arg0Object_311d3c *object, u32 *object2, Arg2Object_626013 *value3)
{
  s32 word;
  u32 value;
  s32 offset;
  LocalView_p2r9g_b16_00_00409458_ptr *object_ptr;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  offset = object->s32_0;
  object_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  word = ((s32) ((__INTPTR_TYPE__) object2)) - offset;
  if ((object_ptr == GT_LOAD_P(void, object->voidptr_8)) || (((void *) object_ptr) != object2))
  {
    fn_str_vector_m_insert_aux_9d19_00409100(object, object2, value3);
    offset = object->s32_0;
  }
  else
  {
    delta = 0;
    if (object_ptr != 0)
    {
      value = value3->u32_8;
      scale_f = value3->f32_c;
      value_f = value3->f32_10;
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
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cbc90);
      FUN_001f6280(((void *) object_ptr) + 0x20, ((void *) value3) + 0x20);
      FUN_001f6280(((void *) object_ptr) + 0x30, ((void *) value3) + 0x30);
      delta = object->s32_4;
      offset = object->s32_0;
    }
    object->s32_4 = delta + 0x40;
  }
  return offset + ((word >> 6) * 0x40);
}
