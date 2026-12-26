/* GT PSP EBOOT 0x0011b6cc - leaf helper */
#include "p2r8_b04_00.h"
void fn_str_assisi_ps2_0011b6cc(Arg0Object_807592 *value, u32 value2, Arg2Object_80d1cd *value3, s32 value4)
{
  Frame_0011b6cc frame;
  void *aux_ptr;
  void *temp_ptr;
  s32 state;
  LocalView_p2r8_b04_00_0011b6cc_ptr *object_ptr;
  LocalView_p2r8_b04_00_0011b6cc_ptr2 *item_ptr;
  u8 *call_ptr;
  GT_PTR32(u8) *data_ptr;
  u32 result;
  float value_f;
  s32 status;
  GT_STORE_P(frame.slot_194[4] , GT_LOAD_P(void, gen_ptr_00486630));
  GT_STORE_P(frame.slot_194[3] , GT_LOAD_P(void, gen_ptr_0048662c));
  GT_STORE_P(frame.slot_194[2] , GT_LOAD_P(void, gen_ptr_00486628));
  GT_STORE_P(frame.slot_194[1] , GT_LOAD_P(void, gen_ptr_00486624));
  GT_STORE_P(frame.slot_194[0] , GT_LOAD_P(void, gen_ptr_00486620));
  result = 0;
  data_ptr = (GT_PTR32(u8) *) frame.slot_194;
  value->f32_218 = GenAddF(value->f32_218, gt_fpu_cvt_s_w((s32) gt_fpu_bits(value3->f32_c)));
  do
  {
    aux_ptr = FUN_000d6458(value2);
    call_ptr = GT_LOAD_P(u8, *data_ptr);
    data_ptr = (GT_PTR32(u8) *) (((u8 *) data_ptr) + 4);
    status = FUN_aae9_00331fd8(aux_ptr, call_ptr);
    if (status == 0)
    {
      result = 1;
    }
  }
  while (data_ptr != (&frame.slot_180));
  if (value->s32_230 == 1)
  {
    FUN_0011a93c(&frame.slot_160, value, value2);
    frame.slot_108 = frame.slot_148;
    frame.slot_104 = frame.slot_144;
    frame.slot_110 = frame.slot_150;
    frame.slot_10c = frame.slot_14c;
    frame.slot_118 = frame.slot_158;
    frame.slot_114 = frame.slot_154;
    GT_STORE_P(frame.slot_120 , GT_LOAD_P(u8, frame.slot_160));
    frame.slot_11c = frame.slot_15c;
  }
  else
    if (value->s32_230 == 2)
  {
    FUN_0011a5bc(data_ptr, value, value2, value4);
    frame.slot_108 = frame.slot_168;
    frame.slot_104 = frame.slot_164;
    frame.slot_110 = frame.slot_170;
    frame.slot_10c = frame.slot_16c;
    frame.slot_118 = frame.slot_178;
    frame.slot_114 = frame.slot_174;
    GT_STORE_P(frame.slot_120 , GT_LOAD_P(u8, frame.slot_180));
    frame.slot_11c = frame.slot_17c;
  }
  else
  {
    status = FUN_001233b4(value->u32_1e0);
    if (status == 0)
    {
      FUN_0011ae68(&frame.slot_140, value, result);
      frame.slot_108 = frame.slot_128;
      frame.slot_104 = frame.slot_124;
      frame.slot_110 = frame.slot_130;
      frame.slot_10c = frame.slot_12c;
      frame.slot_118 = frame.slot_138;
      frame.slot_114 = frame.slot_134;
      GT_STORE_P(frame.slot_120 , GT_LOAD_P(u8, frame.slot_140));
      frame.slot_11c = frame.slot_13c;
    }
    else
    {
      FUN_0011ab20(&frame.slot_120, value, result);
    }
  }
  temp_ptr = ((void *) value) + 0x10;
  GT_STORE_P(value->ptr_1f8 , GT_LOAD_P(u8, frame.slot_120));
  value->f32_1fc = GenBitsF32((u32) frame.slot_11c);
  value->f32_200 = GenBitsF32((u32) frame.slot_118);
  value->f32_204 = GenBitsF32((u32) frame.slot_114);
  value->f32_208 = GenBitsF32((u32) frame.slot_110);
  value->f32_20c = GenBitsF32((u32) frame.slot_10c);
  value->f32_210 = GenBitsF32((u32) frame.slot_104);
  value->f32_214 = GenBitsF32((u32) frame.slot_108);
  FUN_0034a648(temp_ptr);
  FUN_1eba_0034a648(frame.slot_100);
  FUN_1eba_0034a648(frame.slot_c0);
  if (((value4 < 0) || ((state = FUN_35d9_000d890c(value2, value4), state != 1))) || ((object_ptr = FUN_9ec7_000d8d90(value2, value4), object_ptr == 0)))
  {
    value->f32_1e4 = GenBitsF32((u32) 0);
    value->f32_1f0 = GenBitsF32((u32) 0);
    value->f32_1e8 = GenBitsF32((u32) 0);
    value->f32_1ec = GenBitsF32((u32) 0);
    return;
  }
  item_ptr = (void *) GT_LOAD_FN(Vcall_0011b6cc_1, GT_LOAD_P(Vtable_0011b6cc_ptr, object_ptr->ptr_0)->ptr_38)(object_ptr);
  GT_STORE_P(frame.slot_1b4 , GT_LOAD_P(void, item_ptr->voidptr_0));
  frame.slot_1b0 = item_ptr->f32_4;
  frame.slot_1ac = item_ptr->f32_8;
  frame.slot_1a8 = item_ptr->u32_c;
  item_ptr = (void *) GT_LOAD_FN(Vcall_0011b6cc_1, GT_LOAD_P(Vtable_0011b6cc_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  frame.slot_1a4 = GenBitsF32((u32) item_ptr->u32_0);
  frame.slot_1a0 = (float) item_ptr->f32_4;
  frame.slot_19c = (float) item_ptr->f32_8;
  frame.slot_198 = item_ptr->u32_c;
  GT_STORE_P(frame.slot_50 , GT_LOAD_P(void, frame.slot_1b4));
  frame.slot_4c = frame.slot_1b0;
  frame.slot_48 = frame.slot_1ac;
  frame.slot_80 = 0x3f800000;
  frame.slot_70 = 0;
  frame.slot_60 = 0;
  frame.slot_7c = 0;
  frame.slot_6c = 0x3f800000;
  frame.slot_5c = 0;
  frame.slot_78 = 0;
  frame.slot_68 = 0;
  frame.slot_58 = 0x3f800000;
  frame.slot_74 = 0;
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0x3f800000;
  FUN_0034a9d4(frame.slot_100, &frame.slot_80);
  FUN_c667_0034b3b0(frame.slot_1a0, frame.slot_100);
  FUN_650c_0034b2e4(frame.slot_1a4, frame.slot_100);
  FUN_650c_0034b47c(GenNegF(frame.slot_19c), frame.slot_100);
  frame.slot_1b8 = value->f32_20c;
  frame.slot_1bc = value->f32_208;
  frame.slot_1c0 = value->f32_204;
  FUN_b23f_00346a68(&frame.slot_1c0, &frame.slot_1c0, &value->ptr_1f8);
  value_f = (float) FUN_888e_00346720(&frame.slot_1c0);
  FUN_c667_003465e8(GenDivF(1.0f, GenSqrtF(value_f)), &frame.slot_1c0);
  frame.slot_1a4 = fn_str_hbinaryreader_8534_00362e88(frame.slot_1bc);
  frame.slot_1a0 = (float) FUN_00362fbc(frame.slot_1c0, frame.slot_1b8);
  frame.slot_1a0 = GenSubF(frame.slot_1a0, 3.1415927f);
  frame.slot_19c = GenMulF(value->f32_214, 0.017453292f);
  if (3.1415927f < frame.slot_1a0)
  {
    frame.slot_1a0 = GenSubF(frame.slot_1a0, 6.2831855f);
  }
  else
  {
    if ((-3.1415927f) <= frame.slot_1a0)
    {
      value_f = value->f32_210;
      goto label_1;
    }
    frame.slot_1a0 = GenAddF(frame.slot_1a0, 6.2831855f);
  }
  value_f = value->f32_210;
  label_1:
  value->f32_80 = value_f;

  if (value_f < 0.1f)
  {
    value->f32_80 = GenBitsF32((u32) 0x3dcccccd);
  }
  if (80.0f < value->f32_80)
  {
    value->f32_80 = GenBitsF32((u32) 0x42a00000);
  }
  frame.slot_48 = value->f32_200;
  GT_STORE_P(frame.slot_50 , GT_LOAD_P(u8, value->ptr_1f8));
  frame.slot_4c = value->f32_1fc;
  frame.slot_44 = 0x3f800000;
  frame.slot_80 = 0x3f800000;
  frame.slot_6c = 0x3f800000;
  frame.slot_58 = 0x3f800000;
  frame.slot_70 = 0;
  frame.slot_60 = 0;
  frame.slot_7c = 0;
  frame.slot_5c = 0;
  frame.slot_78 = 0;
  frame.slot_68 = 0;
  frame.slot_74 = 0;
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  FUN_0034a9d4(frame.slot_c0, &frame.slot_80);
  FUN_c667_0034b3b0(frame.slot_1a0, frame.slot_c0);
  FUN_c667_0034b2e4(frame.slot_1a4, frame.slot_c0);
  FUN_c667_0034b47c(frame.slot_19c, frame.slot_c0);
  FUN_0034a9d4(temp_ptr, frame.slot_100);
  FUN_0034a9d4(temp_ptr, frame.slot_c0);
  value->f32_1e4 = value->f32_40;
  value->f32_1e8 = value->f32_44;
  value->f32_1ec = value->f32_48;
  value->f32_1f0 = value->f32_4c;
  value->f32_50 = value->f32_1e4;
  value->f32_54 = value->f32_1e8;
  value->f32_58 = value->f32_1ec;
  value->f32_5c = value->f32_1f0;
  value->f32_60 = frame.slot_1a4;
  value->f32_64 = frame.slot_1a0;
  value->f32_68 = frame.slot_19c;
  value->u32_6c = 0;
  return;
}
