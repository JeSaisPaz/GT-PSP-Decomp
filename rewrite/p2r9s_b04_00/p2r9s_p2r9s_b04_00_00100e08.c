/* GT PSP EBOOT 0x00100e08 - leaf helper */
#include "p2r9s_b04_00.h"
float p2r9s_p2r9s_b04_00_00100e08(Arg0Object_c62f48 *value, void *value2, Arg2Object_cd63f9 *object3)
{
  Frame_00100e08 frame;
  LocalView_p2r9s_b04_00_00100e08_tmp *object_ptr;
  s32 state;
  s32 offset;
  LocalView_p2r9s_b04_00_00100e08_tmp4 *item_ptr;
  void *aux_ptr;
  LocalView_p2r9s_b04_00_00100e08_tmp4 *node_ptr;
  s32 delta;
  void *cursor;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  offset = object3->u32_4;
  if ((offset < 0) || (offset == 0))
  {
    frame.slot_4c = -1;
    frame.slot_50 = 0;
    offset = FUN_00100a04(value, frame.slot_80, value2);
    if (offset == 0)
    {
      return 0.0f;
    }
    object3->u32_4 = frame.slot_4c;
    object3->u32_0 = frame.slot_50;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00100e08_tmp, value->ptr_7c);
    offset = frame.slot_4c;
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00100e08_tmp, value->ptr_7c);
  }
  object_ptr = ((void *) object_ptr) + (offset * 0x10);
  offset = (s32) object_ptr->s16_4;
  object_ptr = (LocalView_p2r9s_b04_00_00100e08_tmp *) ((__INTPTR_TYPE__) (((s32) (*((s16 *) (((u8 *) object_ptr) + 2)))) + offset));
  value_f = -1.0f;
  if (((s32) (__INTPTR_TYPE__) offset) < ((s32) (__INTPTR_TYPE__) object_ptr))
  {
    delta = offset << 1;
    factor_f = 3.4028235e+38f;
    cursor = 0;
    value_f = -1.0f;
    do
    {
      item_ptr = (LocalView_p2r9s_b04_00_00100e08_tmp4 *) ((__INTPTR_TYPE__) ((s32) (*((s16 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00100e08_tmp4, value->ptr_64)) + delta)))));
      node_ptr = 0;
      aux_ptr = ((void *) item_ptr) + 1;
      item_ptr = (LocalView_p2r9s_b04_00_00100e08_tmp4 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00100e08_tmp4, value->ptr_60)) + (((s32) ((__INTPTR_TYPE__) item_ptr)) * 0x28));
      if (aux_ptr != ((void *) (__INTPTR_TYPE__) *(u16 *) (void *) (((u8 *) value) + 0x3c)))
      {
        node_ptr = (LocalView_p2r9s_b04_00_00100e08_tmp4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x28));
      }
      node_ptr = (LocalView_p2r9s_b04_00_00100e08_tmp4 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9s_b04_00_00100e08_tmp4, value->ptr_60)))));
      state = FUN_00101594(frame.slot_80, value2, item_ptr, node_ptr, ((void *) item_ptr) + 0xc, ((void *) node_ptr) + 0xc);
      if (((state != 0) || ((state = FUN_00101594(frame.slot_80, value2, ((void *) item_ptr) + 0xc, (LocalView_p2r9s_b04_00_00100e08_tmp4 *) (((u8 *) node_ptr) + 0xc), (LocalView_p2r9s_b04_00_00100e08_tmp4 *) (((u8 *) item_ptr) + 0x18), (LocalView_p2r9s_b04_00_00100e08_tmp4 *) (((u8 *) node_ptr) + 0x18)), state != 0))) && ((scale_f = GenAbsF(frame.slot_78), scale_f < factor_f)))
      {
        value_f = item_ptr->f32_24;
        factor_f = node_ptr->f32_24;
        ratio_f = value->f32_14;
        if (factor_f < value_f)
        {
          factor_f = GenAddF(factor_f, ratio_f);
        }
        value_f = GenAddF(value_f, GenMulF(GenSubF(factor_f, value_f), frame.slot_80[0]));
        factor_f = scale_f;
        if (ratio_f < value_f)
        {
          value_f = GenSubF(value_f, ratio_f);
        }
      }
      cursor = cursor + 1;
      delta = delta + 2;
    }
    while (((u32) ((__UINTPTR_TYPE__) cursor)) != (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - offset));
  }
  return value_f;
}
