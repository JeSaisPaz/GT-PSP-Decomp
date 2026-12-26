/* GT PSP EBOOT 0x0006c5d4 - leaf helper */
#include "p2r9g_b01_00.h"
void p2r9g_p2r9g_b01_00_0006c5d4(Arg0Object_6c8338 *value, Arg1Object_097548 *object2)
{
  Frame_0006c5d4 frame;
  s32 state;
  LocalView_p2r9g_b01_00_0006c5d4_tmp2 *object_ptr;
  u32 *aux_ptr;
  s32 offset;
  LocalView_p2r9g_b01_00_0006c5d4_tmp4 *item_ptr;
  u32 result;
  float value_f;
  float scale_f;
  GT_STORE_P(frame.slot_50 , (void *) (&value->ptr_c));
  offset = 0xc;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_0006c5d4_tmp4, value->ptr_c);
  result = value->u32_8;
  aux_ptr = ((void *) item_ptr) + 0xa0;
  object_ptr = (void *) item_ptr;
  do
  {
    if (object_ptr->s8_98 != '\0')
    {
      scale_f = object_ptr->f32_9c;
      state = fn_str_basic_string_substr_00068be8(result, frame.slot_d0, *aux_ptr);
      if (state != 0)
      {
        scale_f = GenAddF(scale_f, ((float *) (void *) &frame)[offset]);
      }
      *((float *) (((void *) item_ptr) + (offset * 4))) = scale_f;
      object_ptr->u8_98 = 0;
    }
    offset = offset + 1;
    object_ptr = ((void *) object_ptr) + 0xc;
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 12);
  }
  while (offset != 0xf);
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, item_ptr->voidptr_88)) + (-0xc)))) == 0)
  {
    (void) object_ptr;
  }
  else
  {
    object_ptr = (void *) fn_str_basic_string_substr_dcd8_00068be8(result, frame.slot_90, gt_u32_from_ptr(GT_LOAD_P(void, item_ptr->voidptr_88)));
    if (object_ptr == 0)
    {
      (void) object_ptr;
    }
    else
      if (item_ptr->s8_8c == '\0')
    {
      thunk_FUN_0034a994(item_ptr, frame.slot_90, ((void *) item_ptr) + 0x40);
      (void) object_ptr;
    }
    else
    {
      frame.slot_d0[1] = (float) frame.slot_5c;
      frame.slot_d0[3] = (float) frame.slot_54;
      frame.slot_d0[2] = (float) frame.slot_58;
      frame.slot_d0[0] = frame.slot_60;
      item_ptr->f32_30 = frame.slot_60;
      item_ptr->f32_34 = frame.slot_5c;
      item_ptr->f32_38 = frame.slot_58;
      item_ptr->f32_3c = frame.slot_54;
      FUN_0034a9d4(item_ptr, ((void *) item_ptr) + 0x40);
      (void) object_ptr;
    }
  }
  object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) GT_LOAD_P(void, frame.slot_50)));
  scale_f = (float) GT_LOAD_FN(Vcall_0006c5d4_1, GT_LOAD_P(Vtable_0006c5d4_object2, object2->ptr_0)->ptr_1c)(object2);
  value_f = (float) FUN_000670f8(value->u32_8);
  if (object_ptr->f32_94 == 0.0f)
  {
    scale_f = object_ptr->f32_90;
  }
  else
  {
    scale_f = GenAddF(object_ptr->f32_90, GenMulF(GenMulF(scale_f, value_f), object_ptr->f32_94));
    object_ptr->f32_90 = scale_f;
    if (scale_f <= (-180.0f))
    {
      do
      {
        scale_f = GenAddF(scale_f, 360.0f);
      }
      while (scale_f <= (-180.0f));
      object_ptr->f32_90 = scale_f;
    }
    if (180.0f < scale_f)
    {
      do
      {
        scale_f = GenSubF(scale_f, 360.0f);
      }
      while (180.0f < scale_f);
      object_ptr->f32_90 = scale_f;
    }
  }
  if (scale_f != 0.0f)
  {
    frame.slot_d0[0] = object_ptr->f32_30;
    frame.slot_d0[1] = object_ptr->f32_34;
    frame.slot_d0[2] = object_ptr->f32_38;
    frame.slot_d0[3] = object_ptr->f32_3c;
    FUN_0034b174(GenMulF(object_ptr->f32_90, 0.017453292f), object_ptr);
    object_ptr->f32_30 = frame.slot_d0[0];
    object_ptr->f32_34 = frame.slot_d0[1];
    object_ptr->f32_38 = frame.slot_d0[2];
    object_ptr->f32_3c = frame.slot_d0[3];
  }
  return;
}
