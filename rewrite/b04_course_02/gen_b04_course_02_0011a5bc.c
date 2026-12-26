/* GT PSP EBOOT 0x0011a5bc - leaf helper */
#include "b04_course_02.h"
u32 gen_b04_course_02_0011a5bc(u32 value, Arg1Object_a467d8 *value2, u32 value3, u32 value4)
{
  Frame_0011a5bc frame;
  s32 offset;
  u32 result;
  LocalView_b04_course_02_0011a5bc_ptr *object_ptr;
  LocalView_b04_course_02_0011a5bc_ptr2 *item_ptr;
  LocalView_b04_course_02_0011a5bc_ptr3 *node_ptr;
  LocalView_b04_course_02_0011a5bc_fval *record_ptr;
  float value_f;
  s32 word;
  offset = FUN_000d61c8(value3, value4);
  result = FUN_000d6170(value3, offset + 1);
  object_ptr = FUN_9ec7_000d8d90(value3, value4);
  item_ptr = FUN_9ec7_000d8d90(value3, result);
  value2->u32_224 = 0;
  if ((object_ptr != 0) && (item_ptr != 0))
  {
    node_ptr = (void *) GT_LOAD_FN(Vcall_0011a5bc_1, GT_LOAD_P(Vtable_0011a5bc_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr);
    frame.slot_130 = node_ptr->u32_0;
    frame.slot_12c = node_ptr->u32_4;
    frame.slot_128 = node_ptr->f32_8;
    frame.slot_124 = node_ptr->u32_c;
    node_ptr = (void *) GT_LOAD_FN(Vcall_0011a5bc_1, GT_LOAD_P(Vtable_0011a5bc_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    frame.slot_120 = node_ptr->u32_0;
    frame.slot_11c = node_ptr->u32_4;
    frame.slot_118 = (float) node_ptr->f32_8;
    frame.slot_114 = node_ptr->u32_c;
    record_ptr = (void *) GT_LOAD_FN(Vcall_0011a5bc_1, GT_LOAD_P(Vtable_0011a5bc_ptr2, item_ptr->ptr_0)->ptr_38)(item_ptr);
    frame.slot_110 = record_ptr->f32_0;
    frame.slot_10c = record_ptr->f32_4;
    frame.slot_108 = record_ptr->f32_8;
    frame.slot_124 = 0x3f800000;
    frame.slot_140 = frame.slot_130;
    frame.slot_104 = 0x3f800000;
    frame.slot_13c = frame.slot_12c;
    frame.slot_138 = frame.slot_128;
    frame.slot_134 = 0x3f800000;
    FUN_6769_003468d4(&frame.slot_140, &frame.slot_140, &frame.slot_110);
    FUN_1eba_0034a648(frame.slot_100);
    frame.slot_90 = frame.slot_130;
    frame.slot_8c = frame.slot_12c;
    frame.slot_88 = frame.slot_128;
    frame.slot_c0 = 0x3f800000;
    frame.slot_b0 = 0;
    frame.slot_a0 = 0;
    frame.slot_bc = 0;
    frame.slot_ac = 0x3f800000;
    frame.slot_9c = 0;
    frame.slot_b8 = 0;
    frame.slot_a8 = 0;
    frame.slot_98 = 0x3f800000;
    frame.slot_b4 = 0;
    frame.slot_a4 = 0;
    frame.slot_94 = 0;
    frame.slot_84 = 0x3f800000;
    FUN_0034a9d4(frame.slot_100, &frame.slot_c0);
    FUN_650c_0034b3b0(gt_fpu_from_bits(frame.slot_11c), frame.slot_100);
    FUN_650c_0034b2e4(gt_fpu_from_bits(frame.slot_120), frame.slot_100);
    FUN_650c_0034b47c(GenNegF(frame.slot_118), frame.slot_100);
    thunk_FUN_1eba_0034c7b8(frame.slot_100);
    frame.slot_104 = 0x3f800000;
    FUN_00346774(&frame.slot_110, frame.slot_100, &frame.slot_110);
    if (5.0f < frame.slot_110)
    {
      value2->u32_224 = 1;
    }
    else
      if (0.0f < frame.slot_110)
    {
      value2->u32_224 = 0;
    }
    else
      if (frame.slot_110 < (-5.0f))
    {
      value2->u32_224 = 3;
    }
    else
    {
      if (0.0f <= frame.slot_110)
      {
        value_f = value2->f32_218;
        goto label_1;
      }
      value2->u32_224 = 2;
    }
  }
  value_f = value2->f32_218;
  label_1:
  value_f = GenDivF(value_f, 30.0f);

  if (1.0f < value_f)
  {
    value_f = 1.0f;
  }
  word = value2->s32_224;
  frame.slot_6c = ((u32 *) gen_arru8_004ee150)[word * 0x12];
  frame.slot_4c = ((u32 *) gen_arru8_004ee170)[word * 0x12];
  frame.slot_80 = ((u32 *) gen_arru8_004ee13c)[word * 0x12];
  frame.slot_70 = ((u32 *) gen_arru8_004ee14c)[word * 0x12];
  frame.slot_5c = ((u32 *) gen_arru8_004ee160)[word * 0x12];
  frame.slot_58 = ((u32 *) gen_arru8_004ee164)[word * 0x12];
  frame.slot_50 = ((u32 *) gen_arru8_004ee16c)[word * 0x12];
  frame.slot_7c = ((u32 *) gen_arru8_004ee140)[word * 0x12];
  frame.slot_78 = ((u32 *) gen_arru8_004ee144)[word * 0x12];
  frame.slot_74 = ((u32 *) gen_arru8_004ee148)[word * 0x12];
  frame.slot_60 = ((u32 *) gen_arru8_004ee15c)[word * 0x12];
  frame.slot_54 = ((u32 *) gen_arru8_004ee168)[word * 0x12];
  frame.slot_48 = ((u32 *) gen_arru8_004ee174)[word * 0x12];
  frame.slot_44 = ((u32 *) gen_arru8_004ee178)[word * 0x12];
  frame.slot_68 = ((u32 *) gen_arru8_004ee154)[word * 0x12];
  frame.slot_64 = ((u32 *) gen_arru8_004ee158)[word * 0x12];
  frame.slot_40 = *((u32 *) (((u8 *) gen_arru32_004ee17c) + (word * 0x48)));
  frame.slot_3c = ((u32 *) gen_arru8_004ee180)[word * 0x12];
  FUN_0011a2a8(value_f, value, value2, &frame.slot_80);
  return value;
}
