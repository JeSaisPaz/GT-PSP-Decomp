/* GT PSP EBOOT 0x00414650 - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_00414650(u32 *object, void *value2, s32 value3, Arg3Object_33852f *object4)
{
  Frame_00414650 frame;
  void *cursor;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b16_00_00414650_ptr *object_ptr;
  u32 *call_ptr;
  void *data_ptr;
  u8 *object_bytes = (u8 *) object;
  s32 index;
  s32 diff;
  diff = (s32) ((u8 *) value2 - object_bytes);
  index = (s32) ((u32) (diff >> 2) * 0xba2e8ba3u);
  if (0x10 < index)
  {
    GT_STORE_P(frame.slot_44 , (void *) object);
    frame.slot_40 = value3;
    if (value3 == 0)
    {
      data_ptr = (void *) GT_LOAD_P(void, object4->voidptr_3c);
      GT_STORE_P(frame.slot_48 , (void *) value2);
    }
    else
    {
      frame.slot_4c = 0;
      frame.slot_50 = value3;
      GT_STORE_P(frame.slot_48 , (void *) value2);
      do
      {
        frame.slot_f4 = object4->u32_0;
        frame.slot_e0 = object4->f32_14;
        frame.slot_dc = object4->u32_18;
        frame.slot_d0 = object4->f32_24;
        frame.slot_cc = object4->f32_28;
        frame.slot_c4 = object4->f32_30;
        frame.slot_d8 = object4->u32_1c;
        frame.slot_d4 = object4->u32_20;
        frame.slot_c8 = object4->f32_2c;
        frame.slot_f0 = object4->f32_4;
        frame.slot_ec = object4->f32_8;
        frame.slot_e8 = object4->f32_c;
        frame.slot_e4 = object4->u8_10;
        frame.slot_e3 = object4->u8_11;
        frame.slot_c0 = object4->u32_34;
        frame.slot_bc = object4->u32_38;
        cursor = (void *) ((__INTPTR_TYPE__) ((object4->u32_40 - object4->u32_3c) & 0xfffffff0));
        frame.slot_50 = frame.slot_50 + (-1);
        object_ptr = (LocalView_p2r9g_b16_00_00414650_ptr *) (object_bytes + ((((index / 2) * 0xb) * 4)));
        call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0x2c));
        frame.slot_b8 = 0;
        frame.slot_b4 = 0;
        frame.slot_b0 = 0;
        frame.slot_b8 = FUN_00257c20(cursor, 4);
        frame.slot_b0 = (s32) ((__INTPTR_TYPE__) (frame.slot_b8 + cursor));
        frame.slot_b4 = frame.slot_b8;
        frame.slot_b4 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object4->voidptr_3c), GT_LOAD_P(void, object4->voidptr_40), frame.slot_b8, &frame.slot_1bb);
        frame.slot_ac = object4->u32_48;
        data_ptr = (void *) ((__INTPTR_TYPE__) FUN_6b0e_00211d54(&frame.slot_f4, object, object_ptr));
        if (data_ptr == 0)
        {
          data_ptr = (void *) ((__INTPTR_TYPE__) FUN_6b0e_00211d54(&frame.slot_f4, object, call_ptr));
          if (data_ptr == 0)
          {
            data_ptr = (void *) ((__INTPTR_TYPE__) FUN_6b0e_00211d54(&frame.slot_f4, object_ptr, call_ptr));
            if (data_ptr != 0)
            {
              object_ptr = (void *) call_ptr;
            }
            goto label_1;
          }
          frame.slot_1b8 = *object;
          object_ptr = (void *) object;
        }
        else
        {
          data_ptr = (void *) ((__INTPTR_TYPE__) FUN_6b0e_00211d54(&frame.slot_f4, object_ptr, call_ptr));
          if (data_ptr == 0)
          {
            data_ptr = (void *) ((__INTPTR_TYPE__) FUN_6b0e_00211d54(&frame.slot_f4, object, call_ptr));
            if (data_ptr == 0)
            {
              frame.slot_1b8 = *object;
              object_ptr = (void *) object;
              goto label_2;
            }
            object_ptr = (void *) call_ptr;
          }
          else
          {
          }
          label_1:
          frame.slot_1b8 = object_ptr->u32_0;

        }
        label_2:
        frame.slot_1b4 = object_ptr->u32_4;

        frame.slot_1a4 = object_ptr->u32_14;
        frame.slot_1ac = object_ptr->u32_c;
        frame.slot_1a8 = object_ptr->u32_10;
        frame.slot_1b0 = object_ptr->u32_8;
        frame.slot_194 = object_ptr->u32_24;
        frame.slot_190 = object_ptr->u32_28;
        frame.slot_19c = object_ptr->u32_1c;
        frame.slot_198 = object_ptr->u32_20;
        frame.slot_1a0 = object_ptr->u32_18;
        frame.slot_140 = object4->u32_0;
        frame.slot_13c = object4->f32_4;
        frame.slot_138 = object4->f32_8;
        frame.slot_134 = object4->f32_c;
        frame.slot_130 = object4->u8_10;
        frame.slot_12f = object4->u8_11;
        frame.slot_12c = object4->f32_14;
        frame.slot_128 = object4->u32_18;
        frame.slot_124 = object4->u32_1c;
        frame.slot_120 = object4->u32_20;
        frame.slot_11c = object4->f32_24;
        frame.slot_118 = object4->f32_28;
        frame.slot_114 = object4->f32_2c;
        frame.slot_110 = object4->f32_30;
        frame.slot_108 = object4->u32_38;
        frame.slot_10c = object4->u32_34;
        cursor = (void *) ((__INTPTR_TYPE__) ((object4->u32_40 - object4->u32_3c) & 0xfffffff0));
        frame.slot_104 = 0;
        frame.slot_100 = 0;
        frame.slot_fc = 0;
        frame.slot_104 = FUN_00257c20(cursor, 4);
        frame.slot_fc = (s32) ((__INTPTR_TYPE__) (frame.slot_104 + cursor));
        frame.slot_100 = frame.slot_104;
        frame.slot_100 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object4->voidptr_3c), GT_LOAD_P(void, object4->voidptr_40), frame.slot_104, &frame.slot_1bc);
        frame.slot_f8 = object4->u32_48;
        temp_ptr = (void *) FUN_0041267c(object, GT_LOAD_P(u8, frame.slot_48), &frame.slot_1b8, &frame.slot_140);
        FUN_003f1b28(frame.slot_104, frame.slot_100, &frame.slot_1bd);
        if (frame.slot_104 != 0)
        {
          thunk_FUN_00331254(frame.slot_104, ((frame.slot_fc - frame.slot_104) >> 4) << 4, 4);
        }
        FUN_003f1b28(frame.slot_b8, frame.slot_b4, &frame.slot_1be);
        if (frame.slot_b8 != 0)
        {
          thunk_FUN_00331254(frame.slot_b8, ((frame.slot_b0 - frame.slot_b8) >> 4) << 4, 4);
        }
        frame.slot_178 = object4->f32_14;
        frame.slot_174 = object4->u32_18;
        frame.slot_170 = object4->u32_1c;
        frame.slot_16c = object4->u32_20;
        frame.slot_168 = object4->f32_24;
        frame.slot_164 = object4->f32_28;
        frame.slot_160 = object4->f32_2c;
        frame.slot_15c = object4->f32_30;
        frame.slot_18c = object4->u32_0;
        frame.slot_188 = object4->f32_4;
        frame.slot_184 = object4->f32_8;
        frame.slot_180 = object4->f32_c;
        frame.slot_17b = object4->u8_11;
        frame.slot_158 = object4->u32_34;
        frame.slot_154 = object4->u32_38;
        frame.slot_17c = object4->u8_10;
        cursor = (void *) ((__INTPTR_TYPE__) ((object4->u32_40 - object4->u32_3c) & 0xfffffff0));
        frame.slot_150 = 0;
        frame.slot_14c = 0;
        frame.slot_148 = 0;
        frame.slot_150 = FUN_00257c20(cursor, 4);
        frame.slot_148 = (s32) ((__INTPTR_TYPE__) (frame.slot_150 + cursor));
        frame.slot_14c = frame.slot_150;
        frame.slot_14c = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object4->voidptr_3c), GT_LOAD_P(void, object4->voidptr_40), frame.slot_150, &frame.slot_1bf);
        frame.slot_144 = object4->u32_48;
        p2r9g_p2r9g_b16_00_00414650(temp_ptr, (void *) GT_LOAD_P(u8, frame.slot_48), frame.slot_50, (void *) (&frame.slot_18c));
        FUN_003f1b28(frame.slot_150, frame.slot_14c, &frame.slot_1c0);
        if (frame.slot_150 != 0)
        {
          thunk_FUN_00331254(frame.slot_150, ((frame.slot_148 - frame.slot_150) >> 4) << 4, 4);
        }
        diff = (s32) ((u8 *) temp_ptr - (u8 *) GT_LOAD_P(u32, frame.slot_44));
        index = (s32) (((u32) (u32) (diff >> 2) * 0xba2e8ba3u));
        if (index < 0x11)
        {
          return;
        }
        frame.slot_4c = frame.slot_4c + 1;
        GT_STORE_P(frame.slot_48 , (void *) temp_ptr);
      }
      while (frame.slot_40 != frame.slot_4c);
      data_ptr = (void *) GT_LOAD_P(void, object4->voidptr_3c);
    }
    frame.slot_88 = object4->u32_20;
    frame.slot_78 = object4->f32_30;
    frame.slot_94 = object4->f32_14;
    frame.slot_90 = object4->u32_18;
    frame.slot_8c = object4->u32_1c;
    frame.slot_84 = object4->f32_24;
    frame.slot_80 = object4->f32_28;
    frame.slot_7c = object4->f32_2c;
    frame.slot_a4 = object4->f32_4;
    frame.slot_a0 = object4->f32_8;
    frame.slot_9c = object4->f32_c;
    frame.slot_a8 = object4->u32_0;
    frame.slot_70 = object4->u32_38;
    frame.slot_97 = object4->u8_11;
    frame.slot_74 = object4->u32_34;
    frame.slot_98 = object4->u8_10;
    cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, object4->voidptr_40)) - ((u8 *) data_ptr)) & 0xfffffff0));
    frame.slot_6c = 0;
    frame.slot_68 = 0;
    frame.slot_64 = 0;
    frame.slot_6c = FUN_00257c20(cursor, 4);
    frame.slot_64 = (s32) ((__INTPTR_TYPE__) (frame.slot_6c + cursor));
    frame.slot_68 = frame.slot_6c;
    frame.slot_68 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object4->voidptr_3c), GT_LOAD_P(void, object4->voidptr_40), frame.slot_6c, &frame.slot_1b9);
    frame.slot_60 = object4->u32_48;
    FUN_00413e04(object, GT_LOAD_P(u8, frame.slot_48), GT_LOAD_P(u8, frame.slot_48), &frame.slot_a8);
    FUN_003f1b28(frame.slot_6c, frame.slot_68, &frame.slot_1ba);
    if (frame.slot_6c != 0)
    {
      thunk_FUN_00331254(frame.slot_6c, ((frame.slot_64 - frame.slot_6c) >> 4) << 4, 4);
    }
  }
  return;
}
