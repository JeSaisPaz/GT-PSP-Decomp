/* GT PSP EBOOT 0x00211da8 - leaf helper */
#include "p2r9g_b08_00.h"
void p2r9g_p2r9g_b08_00_00211da8(Arg0Object_e32913 *value, Arg1Object_dcc0bc *object2)
{
  Frame_00211da8 frame;
  u8 *cursor;
  float *aux_ptr;
  Arg1Object_dcc0bc *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  object_ptr = (void *) GT_LOAD_P(Arg1Object_dcc0bc, value->ptr_40);
  if (((((s32) ((__INTPTR_TYPE__) object_ptr)) - value->s32_3c) >> 4) == 0)
  {
    if (object_ptr == GT_LOAD_P(void, value->voidptr_44))
    {
      fn_str_vector_m_insert_aux_719b_00412984(&value->s32_3c, object_ptr, object2);
      return;
    }
    if (object_ptr == 0)
    {
      cursor = (u8 *) ((__INTPTR_TYPE__) 0x10);
      goto label_1;
    }
    value_f = object2->f32_0;
    ratio_f = object2->f32_4;
    scale_f = object2->f32_8;
    object_ptr->f32_c = object2->f32_c;
    object_ptr->f32_0 = value_f;
    object_ptr->f32_4 = ratio_f;
    object_ptr->f32_8 = scale_f;
    cursor = (void *) GT_LOAD_P(Arg1Object_dcc0bc, value->ptr_40);
  }
  else
  {
    cursor = (void *) GT_LOAD_P(Arg1Object_dcc0bc, value->ptr_40);
    frame.slot_20 = *((float *) (cursor + (-0x10)));
    if (frame.slot_20 < object2->f32_0)
    {
      frame.slot_20 = object2->f32_0;
    }
    frame.slot_1c = *((float *) (cursor + (-0xc)));
    if ((*((float *) (cursor + (-0xc)))) < object2->f32_4)
    {
      frame.slot_1c = object2->f32_4;
    }
    frame.slot_18 = *((float *) (cursor + (-8)));
    if (object2->f32_8 <= (*((float *) (cursor + (-8)))))
    {
      frame.slot_18 = object2->f32_8;
    }
    frame.slot_14 = *((float *) (cursor + (-4)));
    if (object2->f32_c <= (*((float *) (cursor + (-4)))))
    {
      frame.slot_14 = object2->f32_c;
    }
    if ((frame.slot_18 <= frame.slot_20) || (frame.slot_14 <= frame.slot_1c))
    {
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
      frame.slot_14 = frame.slot_1c;
      frame.slot_18 = frame.slot_20;
    }
    else
    {
      aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_44);
    }
    if (((void *) object_ptr) == aux_ptr)
    {
      fn_str_vector_m_insert_aux_719b_00412984(&value->s32_3c, GT_LOAD_P(Arg1Object_dcc0bc, value->ptr_40), &frame.slot_20);
      return;
    }
    if (object_ptr == 0)
    {
      cursor = (u8 *) ((__INTPTR_TYPE__) 0x10);
      goto label_1;
    }
    object_ptr->f32_c = frame.slot_14;
    object_ptr->f32_0 = frame.slot_20;
    object_ptr->f32_4 = frame.slot_1c;
    object_ptr->f32_8 = frame.slot_18;
    cursor = (void *) GT_LOAD_P(Arg1Object_dcc0bc, value->ptr_40);
  }
  cursor = cursor + 0x10;
  label_1:
  GT_STORE_P(value->ptr_40 , (void *) cursor);

  return;
}
