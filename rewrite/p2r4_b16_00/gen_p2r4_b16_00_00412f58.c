/* GT PSP EBOOT 0x00412f58 - leaf helper */
#include "p2r4_b16_00.h"
void gen_p2r4_b16_00_00412f58(void *value, u32 *object2, Arg2Object_a0c5eb *object3)
{
  u8 *value_bytes = (u8 *) value;
  Frame_00412f58 frame;
  u32 offset;
  s32 state;
  s32 word;
  u32 *aux_ptr;
  LocalView_p2r4_b16_00_00412f58_ptr2 *object_ptr;
  if ((((s32) ((u32) ((((u8 *) object2) - value_bytes) >> 2) * 0xba2e8ba3u))) < 0x11)
  {
    frame.slot_100 = object3->f32_20;
    frame.slot_f0 = object3->f32_30;
    frame.slot_108 = object3->f32_18;
    frame.slot_104 = object3->f32_1c;
    frame.slot_f8 = object3->f32_28;
    frame.slot_f4 = object3->f32_2c;
    frame.slot_10c = object3->f32_14;
    frame.slot_fc = object3->f32_24;
    frame.slot_11c = object3->f32_4;
    frame.slot_118 = object3->f32_8;
    frame.slot_114 = object3->f32_c;
    frame.slot_110 = object3->u8_10;
    frame.slot_e8 = object3->u32_38;
    frame.slot_120 = object3->u32_0;
    frame.slot_ec = object3->u32_34;
    frame.slot_10f = object3->u8_11;
    offset = (object3->u32_40 - object3->u32_3c) & 0xfffffff0;
    frame.slot_e4 = 0;
    frame.slot_e0 = 0;
    frame.slot_dc = 0;
    frame.slot_e4 = FUN_2dd3_00257c20(offset, 4);
    frame.slot_dc = frame.slot_e4 + offset;
    frame.slot_e0 = frame.slot_e4;
    frame.slot_e0 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object3->voidptr_3c), GT_LOAD_P(void, object3->voidptr_40), frame.slot_e4, &frame.slot_19f);
    frame.slot_d8 = object3->u32_48;
    FUN_00412b9c(value, object2, &frame.slot_120);
    FUN_003f1b28(frame.slot_e4, frame.slot_e0, &frame.slot_1a0);
    word = frame.slot_dc - frame.slot_e4;
    state = frame.slot_e4;
  }
  else
  {
    frame.slot_74 = object3->f32_14;
    frame.slot_70 = object3->f32_18;
    frame.slot_6c = object3->f32_1c;
    frame.slot_68 = object3->f32_20;
    frame.slot_64 = object3->f32_24;
    frame.slot_60 = object3->f32_28;
    frame.slot_5c = object3->f32_2c;
    frame.slot_58 = object3->f32_30;
    frame.slot_84 = object3->f32_4;
    frame.slot_80 = object3->f32_8;
    frame.slot_7c = object3->f32_c;
    frame.slot_88 = object3->u32_0;
    frame.slot_50 = object3->u32_38;
    frame.slot_54 = object3->u32_34;
    frame.slot_78 = object3->u8_10;
    frame.slot_77 = object3->u8_11;
    offset = (object3->u32_40 - object3->u32_3c) & 0xfffffff0;
    object_ptr = (void *) (value_bytes + 0x2c0);
    frame.slot_4c = 0;
    frame.slot_48 = 0;
    frame.slot_44 = 0;
    frame.slot_4c = FUN_2dd3_00257c20(offset, 4);
    frame.slot_44 = frame.slot_4c + offset;
    frame.slot_48 = frame.slot_4c;
    frame.slot_48 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object3->voidptr_3c), GT_LOAD_P(void, object3->voidptr_40), frame.slot_4c, &frame.slot_199);
    frame.slot_40 = object3->u32_48;
    FUN_cfc7_00412b9c(value, object_ptr, &frame.slot_88);
    FUN_003f1b28(frame.slot_4c, frame.slot_48, &frame.slot_19a);
    if (frame.slot_4c != 0)
    {
      thunk_FUN_00331254(frame.slot_4c, ((frame.slot_44 - frame.slot_4c) >> 4) << 4, 4);
    }
    frame.slot_b4 = object3->f32_20;
    frame.slot_a4 = object3->f32_30;
    frame.slot_c0 = object3->f32_14;
    frame.slot_bc = object3->f32_18;
    frame.slot_b8 = object3->f32_1c;
    frame.slot_b0 = object3->f32_24;
    frame.slot_ac = object3->f32_28;
    frame.slot_a8 = object3->f32_2c;
    frame.slot_d4 = object3->u32_0;
    frame.slot_d0 = object3->f32_4;
    frame.slot_cc = object3->f32_8;
    frame.slot_c8 = object3->f32_c;
    frame.slot_c3 = object3->u8_11;
    frame.slot_a0 = object3->u32_34;
    frame.slot_9c = object3->u32_38;
    frame.slot_c4 = object3->u8_10;
    offset = (object3->u32_40 - object3->u32_3c) & 0xfffffff0;
    frame.slot_98 = 0;
    frame.slot_94 = 0;
    frame.slot_90 = 0;
    frame.slot_98 = FUN_2dd3_00257c20(offset, 4);
    frame.slot_90 = frame.slot_98 + offset;
    frame.slot_94 = frame.slot_98;
    frame.slot_94 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object3->voidptr_3c), GT_LOAD_P(void, object3->voidptr_40), frame.slot_98, &frame.slot_19b);
    frame.slot_8c = object3->u32_48;
    if (((void *) object_ptr) != object2)
    {
      do
      {
        frame.slot_198 = object_ptr->u32_0;
        frame.slot_194 = object_ptr->u32_4;
        frame.slot_190 = object_ptr->u32_8;
        frame.slot_18c = object_ptr->u32_c;
        frame.slot_184 = object_ptr->u32_14;
        frame.slot_180 = object_ptr->u32_18;
        frame.slot_188 = object_ptr->u32_10;
        frame.slot_170 = object_ptr->u32_28;
        frame.slot_17c = object_ptr->u32_1c;
        frame.slot_174 = object_ptr->u32_24;
        frame.slot_178 = object_ptr->u32_20;
        frame.slot_16c = frame.slot_d4;
        frame.slot_168 = frame.slot_d0;
        frame.slot_164 = frame.slot_cc;
        frame.slot_160 = frame.slot_c8;
        frame.slot_15c = frame.slot_c4;
        frame.slot_15b = frame.slot_c3;
        frame.slot_158 = frame.slot_c0;
        frame.slot_154 = frame.slot_bc;
        frame.slot_150 = frame.slot_b8;
        frame.slot_14c = frame.slot_b4;
        offset = (frame.slot_94 - frame.slot_98) & 0xfffffff0;
        frame.slot_148 = frame.slot_b0;
        frame.slot_144 = frame.slot_ac;
        frame.slot_140 = frame.slot_a8;
        frame.slot_13c = frame.slot_a4;
        frame.slot_134 = frame.slot_9c;
        frame.slot_138 = frame.slot_a0;
        frame.slot_130 = 0;
        frame.slot_12c = 0;
        frame.slot_128 = 0;
        frame.slot_130 = FUN_2dd3_00257c20(offset, 4);
        frame.slot_128 = frame.slot_130 + offset;
        frame.slot_12c = frame.slot_130;
        frame.slot_12c = FUN_00411f9c(frame.slot_98, frame.slot_94, frame.slot_130, &frame.slot_19c);
        aux_ptr = ((void *) object_ptr) + 0x2c;
        frame.slot_124 = frame.slot_8c;
        FUN_0041283c(object_ptr, &frame.slot_198, &frame.slot_16c);
        FUN_003f1b28(frame.slot_130, frame.slot_12c, &frame.slot_19d);
        if (frame.slot_130 != 0)
        {
          thunk_FUN_00331254(frame.slot_130, ((frame.slot_128 - frame.slot_130) >> 4) << 4, 4);
        }
        object_ptr = (void *) aux_ptr;
      }
      while (object2 != aux_ptr);
    }
    FUN_003f1b28(frame.slot_98, frame.slot_94, &frame.slot_19e);
    word = frame.slot_90 - frame.slot_98;
    state = frame.slot_98;
  }
  if (state != 0)
  {
    thunk_FUN_00331254(state, (word >> 4) << 4, 4);
  }
  return;
}
