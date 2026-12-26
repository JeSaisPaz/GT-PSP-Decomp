/* GT PSP EBOOT 0x002f9a58 - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002f9a58(Arg0Object_0f1ceb *value, u32 value2, u32 value3, s32 value4, s32 value5, u32 value6, u32 value7, Arg7Object_0f1ceb *value8, u32 value9, u32 value10, u32 value11, u32 *object12)
{
  Frame_002f9a58 frame;
  LocalView_p2r9g_b11_00_002f9a58_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002f9a58_ptr *item_ptr;
  u32 result;
  u32 offset;
  void *cursor;
  float value_f;
  float scale_f;
  u64 call_result;
  s32 state;
  cursor = (LocalView_p2r9g_b11_00_NestedView_002f9a58_1 *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002f9a58_1, value->ptr_d8)) + (value4 * 0x200)) + 0x80);
  if (0 < ((s32) value6))
  {
    offset = 0;
    frame.slot_50 = value2;
    frame.slot_4c = value3;
    frame.slot_48 = value4;
    frame.slot_44 = value7;
    do
    {
      state = FUN_002ff170(cursor, frame.slot_44, value5, &frame.slot_c8);
      if ((-1) < state)
      {
        frame.slot_cc = value5;
        call_result = FUN_00442034(value, &frame.slot_cc);
        item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) (((u64) call_result) >> 0x20))));
        frame.slot_74 = item_ptr->u32_0;
        frame.slot_70 = item_ptr->u32_4;
        frame.slot_6c = item_ptr->u32_8;
        frame.slot_60 = call_result;
        frame.slot_ac = call_result;
        FUN_56fb_003a8284(frame.slot_98, (s32) call_result, &frame.slot_74);
        call_result = FUN_003d8cb8(frame.slot_98, ((void *) value) + 0x20);
        frame.slot_60 = call_result;
        frame.slot_b4 = call_result;
        FUN_003aa2fc(frame.slot_8c, (s32) call_result, (s32) (((u64) call_result) >> 0x20));
        result = FUN_00441d8c((cursor + (state * 0x10)) + 0xe0);
        call_result = FUN_3db4_003aa278(value, result);
        frame.slot_bc = call_result;
        frame.slot_60 = call_result;
        item_ptr = (void *) FUN_003aa28c(&frame.slot_bc);
        FUN_b23f_003a8284(&frame.slot_74, GT_LOAD_P(void, item_ptr->voidptr_0), GT_LOAD_P(void, item_ptr->voidptr_4));
        FUN_003aa364(frame.slot_80, &frame.slot_74);
        call_result = FUN_003a8270(frame.slot_8c, ((void *) value8) + 0x20);
        frame.slot_60 = call_result;
        frame.slot_c4 = call_result;
        FUN_2d65_003a8428(frame.slot_a4, (s32) call_result, (s32) (((u64) call_result) >> 0x20));
        object_ptr = (void *) FUN_002fdf0c(frame.slot_50, &value11, 1, frame.slot_4c, frame.slot_48, state, frame.slot_98, value9, value10, offset, frame.slot_a4, frame.slot_80, item_ptr);
        if (object_ptr == 0)
        {
          return value11;
        }
        object_ptr->u32_30 = frame.slot_c8;
        value_f = GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002f9a58_1, value->ptr_d8)->f32_64;
        scale_f = GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002f9a58_1, value8->ptr_d8)->f32_64;
        object_ptr->f32_24 = GenMulF(GenAddF(GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002f9a58_1, value->ptr_d8)->f32_68, GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002f9a58_1, value8->ptr_d8)->f32_68), 0.5f);
        object_ptr->f32_28 = GenMulF(GenAddF(value_f, scale_f), 0.5f);
        object_ptr->f32_2c = GenMulF(GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002f9a58_1, value->ptr_d8)->f32_6c, GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002f9a58_1, value8->ptr_d8)->f32_6c);
        *object12 = (*object12) | (1 << (offset & 0x1f));
      }
      offset = offset + 1;
      value5 = value5 + 0x10;
    }
    while (value6 != offset);
  }
  return value11;
}
