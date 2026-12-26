/* GT PSP EBOOT 0x000fe65c - leaf helper */
#include "p2r9g_b03_00.h"
float p2r9g_p2r9g_b03_00_000fe65c(Arg0Object_d26d39 *value, void *value2, Arg2Object_129224 *object3)
{
  Frame_000fe65c frame;
  s32 offset;
  LocalView_p2r9g_b03_00_000fe65c_tmp2 *object_ptr;
  u32 word;
  LocalView_p2r9g_b03_00_000fe65c_tmp4 *item_ptr;
  void *aux_ptr;
  u32 delta;
  LocalView_p2r9g_b03_00_000fe65c_tmp4 *node_ptr;
  void *cursor;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  u8 *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  call_ptr = (void *) GT_LOAD_P(void, object3->voidptr_4);
  if ((((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0) || (call_ptr == 0))
  {
    GT_STORE_P(frame.slot_4c , (void *) ((__INTPTR_TYPE__) (-1)));
    ratio_f = 0.0f;
    frame.slot_50 = 0;
    call_ptr = (void *) FUN_000fe554(value, frame.slot_80, value2);
    if (call_ptr == 0)
    {
      return ratio_f;
    }
    GT_STORE_P(object3->ptr_4 , (void *) GT_LOAD_P(void, frame.slot_4c));
    object3->u32_0 = frame.slot_50;
    offset = value->s32_8c;
    temp_ptr = (void *) GT_LOAD_P(void, frame.slot_4c);
    call_ptr = temp_ptr;
  }
  else
  {
    temp_ptr = call_ptr;
    offset = value->s32_8c;
  }
  if ((offset == 0) || (value->s32_90 == 0))
  {
    word = *((u32 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) value)) + ((u32) ((__UINTPTR_TYPE__) temp_ptr)))) + 4)));
    delta = word >> 0x10;
    call_ptr = (void *) ((__INTPTR_TYPE__) (delta + (word & 0xffff)));
  }
  else
  {
    object_ptr = (LocalView_p2r9g_b03_00_000fe65c_tmp2 *) (((u8 *) GT_LOAD_P(void, value->voidptr_90)) + (((s32) ((__INTPTR_TYPE__) call_ptr)) * 0xc));
    delta = (u32) object_ptr->s16_a;
    call_ptr = (void *) ((__INTPTR_TYPE__) (delta + ((s32) object_ptr->s16_8)));
  }
  ratio_f = 0.0f;
  if (((s32) (((u32) ((s32) delta)))) < ((s32) (((u32) ((__UINTPTR_TYPE__) call_ptr)))))
  {
    offset = delta << 1;
    factor_f = 3.4028235e+38f;
    cursor = 0;
    do
    {
      item_ptr = (LocalView_p2r9g_b03_00_000fe65c_tmp4 *) ((__INTPTR_TYPE__) ((s32) (*((s16 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fe65c_tmp4, value->ptr_60)) + offset)))));
      node_ptr = 0;
      data_ptr = ((void *) item_ptr) + 1;
      item_ptr = (LocalView_p2r9g_b03_00_000fe65c_tmp4 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fe65c_tmp4, value->ptr_58)) + (((s32) ((__INTPTR_TYPE__) item_ptr)) * 0x28));
      if (data_ptr != GT_LOAD_P(void, value->voidptr_54))
      {
        node_ptr = (LocalView_p2r9g_b03_00_000fe65c_tmp4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) data_ptr)) * 0x28));
      }
      node_ptr = (LocalView_p2r9g_b03_00_000fe65c_tmp4 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b03_00_000fe65c_tmp4, value->ptr_58)))));
      data_ptr = (void *) FUN_00101594(frame.slot_80, value2, item_ptr, node_ptr, ((void *) item_ptr) + 0xc, ((void *) node_ptr) + 0xc);
      if (((data_ptr != 0) || ((data_ptr = (void *) FUN_00101594(frame.slot_80, value2, ((void *) item_ptr) + 0xc, ((void *) node_ptr) + 0xc, (LocalView_p2r9g_b03_00_000fe65c_tmp4 *) (((u8 *) item_ptr) + 0x18), (LocalView_p2r9g_b03_00_000fe65c_tmp4 *) (((u8 *) node_ptr) + 0x18)), data_ptr != 0))) && ((value_f = GenAbsF(frame.slot_78), value_f < factor_f)))
      {
        ratio_f = item_ptr->f32_24;
        factor_f = node_ptr->f32_24;
        scale_f = value->f32_14;
        if (factor_f < ratio_f)
        {
          factor_f = GenAddF(factor_f, scale_f);
        }
        ratio_f = GenAddF(ratio_f, GenMulF(GenSubF(factor_f, ratio_f), frame.slot_80[0]));
        factor_f = value_f;
        if (scale_f < ratio_f)
        {
          ratio_f = GenSubF(ratio_f, scale_f);
        }
      }
      cursor = cursor + 1;
      offset = offset + 2;
    }
    while ((((s32) ((__INTPTR_TYPE__) call_ptr)) - delta) != ((u32) ((__UINTPTR_TYPE__) cursor)));
  }
  else
  {
    ratio_f = 0.0f;
  }
  return ratio_f;
}
