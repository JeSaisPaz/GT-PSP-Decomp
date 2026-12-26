/* GT PSP EBOOT 0x002f9cd8 - leaf helper */
#include "p2r9g_b11_01.h"
u32 p2r9g_p2r9g_b11_01_002f9cd8(Arg0Object_b8c720 *value, u32 value2, u32 value3, s32 value4, void *value5, u32 value6, Arg6Object_4ee95e *value7, u32 value8, s32 value9, u32 value10, u32 value11)
{
  Frame_002f9cd8 frame;
  u32 word;
  LocalView_p2r9g_b11_01_002f9cd8_tmp2 *object_ptr;
  LocalView_p2r9g_b11_01_002f9cd8_ptr *item_ptr;
  u32 data_word;
  LocalView_p2r9g_b11_01_002f9cd8_ptr2 *node_ptr;
  LocalView_p2r9g_b11_01_002f9cd8_ptr3 *record_ptr;
  s32 offset;
  LocalView_p2r9g_b11_01_002f9cd8_tmp5 *owner_ptr;
  float value_f;
  float scale_f;
  u64 result;
  word = value11;
  owner_ptr = (LocalView_p2r9g_b11_01_002f9cd8_tmp5 *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_tmp5, value7->ptr_d8)) + (value9 * 0x200)) + 0x80);
  data_word = owner_ptr->u32_1fc;
  GT_STORE_P(frame.slot_5c , (void *) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002f9cd8_2, value->ptr_d8)) + (value4 * 0x200)) + 0x80));
  node_ptr = ((void *) owner_ptr) + 0x1c0;
  if (((data_word & 0x3fffffff) >> 0x19) != 0)
  {
    offset = 0;
    frame.slot_58 = value2;
    frame.slot_54 = value3;
    frame.slot_50 = value4;
    frame.slot_4c = value6;
    frame.slot_48 = value8;
    do
    {
      if ((((1 << (node_ptr->u8_0 & 0x1f)) & word) == 0) && ((word & (1 << (node_ptr->u8_1 & 0x1f))) == 0))
      {
        record_ptr = (((u32) node_ptr->u8_0) * 0x10) + value5;
        result = FUN_00441f44(value5 + (((u32) node_ptr->u8_1) * 0x10), record_ptr);
        GT_STORE_P(frame.slot_144 , (void *) (&frame.slot_100));
        frame.slot_70 = result;
        frame.slot_100 = result;
        FUN_00442658(&frame.slot_8c, (s32) result, (s32) (((u64) result) >> 0x20));
        frame.slot_e0 = frame.slot_8c;
        frame.slot_dc = frame.slot_88;
        frame.slot_d8 = frame.slot_84;
        object_ptr = (void *) FUN_002ff2a8(GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_tmp2, frame.slot_5c), record_ptr, &frame.slot_e0, &frame.slot_140, &frame.slot_13c);
        if (object_ptr == 0)
        {
          data_word = owner_ptr->u32_1fc;
        }
        else
        {
          frame.slot_e8 = record_ptr->u32_4;
          frame.slot_e4 = record_ptr->u32_8;
          frame.slot_ec = record_ptr->u32_0;
          GT_STORE_P(frame.slot_148 , (void *) record_ptr);
          frame.slot_60 = FUN_002ff6f8(GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_tmp2, frame.slot_5c), frame.slot_4c, &frame.slot_ec, &frame.slot_e0, &frame.slot_138, frame.slot_d4, &frame.slot_134);
          if (frame.slot_60 < 0)
          {
            data_word = owner_ptr->u32_1fc;
          }
          else
          {
            if (frame.slot_134 < frame.slot_140)
            {
              frame.slot_134 = frame.slot_140;
            }
            if (frame.slot_13c < frame.slot_134)
            {
              frame.slot_134 = frame.slot_13c;
            }
            GT_STORE_P(frame.slot_14c , (void *) record_ptr);
            result = FUN_00441ea8(frame.slot_134, &frame.slot_e0);
            frame.slot_118 = result;
            frame.slot_70 = result;
            result = FUN_00442048(&frame.slot_14c, &frame.slot_118);
            frame.slot_110 = result;
            frame.slot_70 = result;
            result = FUN_00441f30(value, &frame.slot_110);
            item_ptr = (LocalView_p2r9g_b11_01_002f9cd8_ptr *) ((__INTPTR_TYPE__) (((u64) result) >> 0x20));
            record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_ptr3, item_ptr->ptr_0)->voidptr_0);
            frame.slot_98 = record_ptr->u32_0;
            frame.slot_94 = record_ptr->u32_4;
            frame.slot_90 = record_ptr->u32_8;
            record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_ptr3, item_ptr->ptr_4);
            frame.slot_108 = result;
            frame.slot_70 = result;
            FUN_003b7ecc(&frame.slot_8c, GT_LOAD_P(void, record_ptr->voidptr_0), &record_ptr->u32_4);
            FUN_003aa2fc(frame.slot_a4, &frame.slot_98, &frame.slot_8c);
            FUN_003a8284(frame.slot_c8, (u32) frame.slot_108, frame.slot_a4);
            result = FUN_003d8cb8(frame.slot_c8, ((void *) value) + 0x20);
            frame.slot_70 = result;
            frame.slot_120 = result;
            FUN_2d65_003aa2fc(frame.slot_bc, (s32) result, (s32) (((u64) result) >> 0x20));
            result = FUN_003aa278(value, frame.slot_d4);
            frame.slot_128 = result;
            frame.slot_70 = result;
            record_ptr = (void *) FUN_003aa28c(&frame.slot_128);
            FUN_b23f_003a8284(&frame.slot_8c, GT_LOAD_P(void, record_ptr->voidptr_0), GT_LOAD_P(void, record_ptr->voidptr_4));
            FUN_003aa364(frame.slot_b0, &frame.slot_8c);
            result = FUN_003a8270(frame.slot_bc, ((void *) value7) + 0x20);
            frame.slot_70 = result;
            frame.slot_130 = result;
            FUN_003a8428(frame.slot_f8, (s32) result, (s32) (((u64) result) >> 0x20));
            object_ptr = (void *) FUN_002fdf0c(frame.slot_58, &value10, 2, frame.slot_54, frame.slot_50, frame.slot_60, frame.slot_c8, frame.slot_48, value9, offset, frame.slot_f8, frame.slot_b0, record_ptr);
            if (object_ptr == 0)
            {
              return value10;
            }
            object_ptr->u32_30 = frame.slot_138;
            value_f = GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002f9cd8_2, value->ptr_d8)->f32_64;
            scale_f = GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_tmp5, value7->ptr_d8)->f32_64;
            object_ptr->f32_24 = GenMulF(GenAddF(GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002f9cd8_2, value->ptr_d8)->f32_68, GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_tmp5, value7->ptr_d8)->f32_68), 0.5f);
            object_ptr->f32_28 = GenMulF(GenAddF(value_f, scale_f), 0.5f);
            object_ptr->f32_2c = GenMulF(GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002f9cd8_2, value->ptr_d8)->f32_6c, GT_LOAD_P(LocalView_p2r9g_b11_01_002f9cd8_tmp5, value7->ptr_d8)->f32_6c);
            data_word = owner_ptr->u32_1fc;
          }
        }
      }
      offset = offset + 1;
      node_ptr = ((void *) node_ptr) + 2;
    }
    while (offset < ((s32) ((data_word & 0x3fffffff) >> 0x19)));
  }
  return value10;
}
