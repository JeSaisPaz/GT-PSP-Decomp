/* GT PSP EBOOT 0x0011fe0c - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011fe0c(Arg0Object_8b2b06 *value, Arg1Object_62319f *value2)
{
  Frame_0011fe0c frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  float *aux_ptr;
  float value_f;
  gen_data_004ee874 = gen_data_004ef6c0;
  gen_data_004ee864 = gen_data_004ef6c8;
  gen_data_004ee870 = gen_data_004ef6bc;
  gen_data_004ee860 = gen_data_004ef6c8;
  frame.slot_a0 = value2->f32_50;
  frame.slot_9c = value2->f32_54;
  if (value->u8_2c == '\x01')
  {
    value->f32_c = frame.slot_a0;
    value->f32_10 = frame.slot_9c;
    value->f32_14 = GenBitsF32((u32) frame.slot_88);
    value->f32_18 = GenBitsF32((u32) frame.slot_84);
    value->u8_2c = 0;
  }
  aux_ptr = &value->f32_c;
  frame.slot_94 = frame.slot_84;
  frame.slot_98 = frame.slot_88;
  frame.slot_90 = frame.slot_a0;
  frame.slot_8c = frame.slot_9c;
  FUN_776c_003468d4(&frame.slot_a0, &frame.slot_a0, aux_ptr);
  frame.slot_7c = frame.slot_9c;
  frame.slot_80 = frame.slot_a0;
  frame.slot_78 = frame.slot_98;
  frame.slot_74 = frame.slot_94;
  if (3.1415927f < frame.slot_a0)
  {
    frame.slot_80 = GenSubF(frame.slot_a0, 6.2831855f);
  }
  else
    if (frame.slot_a0 < (-3.1415927f))
  {
    frame.slot_80 = GenAddF(frame.slot_a0, 6.2831855f);
  }
  if (3.1415927f < frame.slot_9c)
  {
    frame.slot_7c = GenSubF(frame.slot_9c, 6.2831855f);
  }
  else
    if (frame.slot_9c < (-3.1415927f))
  {
    frame.slot_7c = GenAddF(frame.slot_9c, 6.2831855f);
  }
  frame.slot_c0 = frame.slot_80;
  frame.slot_b4 = frame.slot_94;
  frame.slot_b8 = frame.slot_98;
  frame.slot_bc = frame.slot_7c;
  FUN_00346918(&frame.slot_c0, &frame.slot_c0, gen_arrfloat_004ee870);
  frame.slot_c8 = value->f32_24;
  frame.slot_c4 = value->f32_28;
  frame.slot_d0 = value->f32_1c;
  frame.slot_cc = value->f32_20;
  FUN_6769_00346918(&frame.slot_d0, &frame.slot_d0, gen_arrfloat_004ee860);
  frame.slot_b0 = frame.slot_c0;
  frame.slot_ac = frame.slot_bc;
  frame.slot_a8 = frame.slot_b8;
  frame.slot_a4 = frame.slot_b4;
  FUN_50e3_003468d4(&frame.slot_b0, &frame.slot_b0, &frame.slot_d0);
  frame.slot_e0 = frame.slot_b0;
  frame.slot_dc = frame.slot_ac;
  frame.slot_d8 = frame.slot_a8;
  frame.slot_d4 = frame.slot_a4;
  frame.slot_80 = frame.slot_b0;
  frame.slot_7c = frame.slot_ac;
  frame.slot_78 = frame.slot_a8;
  frame.slot_74 = frame.slot_a4;
  FUN_f959_003466a0(gen_fdata_004d9d68, &frame.slot_e0);
  FUN_776c_00346890(&value->f32_1c, &value->f32_1c, &frame.slot_e0);
  frame.slot_ec = value->f32_20;
  frame.slot_e8 = value->f32_24;
  frame.slot_f0 = value->f32_1c;
  frame.slot_e4 = value->f32_28;
  FUN_003466a0(gen_fdata_004d9d68, &frame.slot_f0);
  FUN_50e3_00346890(aux_ptr, aux_ptr, &frame.slot_f0);
  value_f = *aux_ptr;
  if (3.1415927f < value_f)
  {
    *aux_ptr = GenSubF(value_f, 6.2831855f);
  }
  else
  {
    if ((-3.1415927f) <= value_f)
    {
      value_f = value->f32_10;
      goto label_1;
    }
    *aux_ptr = GenAddF(value_f, 6.2831855f);
  }
  value_f = value->f32_10;
  label_1:
  if (3.1415927f < value_f)
  {
    value->f32_10 = GenSubF(value_f, 6.2831855f);
  }
  else
    if (value_f < (-3.1415927f))
  {
    value->f32_10 = GenAddF(value_f, 6.2831855f);
  }

  frame.slot_40 = value2->f32_40;
  frame.slot_38 = value2->f32_48;
  frame.slot_3c = value2->f32_44;
  value2 = ((void *) value2) + 0xc0;
  frame.slot_34 = 0x3f800000;
  frame.slot_70 = 0x3f800000;
  frame.slot_5c = 0x3f800000;
  frame.slot_48 = 0x3f800000;
  frame.slot_60 = 0;
  frame.slot_50 = 0;
  frame.slot_6c = 0;
  frame.slot_4c = 0;
  frame.slot_68 = 0;
  frame.slot_58 = 0;
  frame.slot_64 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  FUN_0034a9d4(value2, &frame.slot_70);
  FUN_c667_0034b3b0(value->f32_10, value2);
  FUN_c667_0034b2e4(*aux_ptr, value2);
  return;
}
