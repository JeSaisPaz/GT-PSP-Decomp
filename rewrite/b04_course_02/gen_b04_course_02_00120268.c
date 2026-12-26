/* GT PSP EBOOT 0x00120268 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_00120268(Arg0Object_8b2b06 *value, Arg1Object_62319f *value2)
{
  Frame_00120268 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  float *aux_ptr;
  float value_f;
  frame.slot_90 = value2->f32_50;
  frame.slot_8c = value2->f32_54;
  if (value->u8_2c == '\x01')
  {
    value->f32_c = frame.slot_90;
    value->f32_10 = frame.slot_8c;
    value->f32_14 = GenBitsF32((u32) frame.slot_78);
    value->f32_18 = GenBitsF32((u32) frame.slot_74);
    value->u8_2c = 0;
  }
  aux_ptr = &value->f32_c;
  frame.slot_84 = frame.slot_74;
  frame.slot_88 = frame.slot_78;
  frame.slot_80 = frame.slot_90;
  frame.slot_7c = frame.slot_8c;
  FUN_776c_003468d4(&frame.slot_90, &frame.slot_90, aux_ptr);
  frame.slot_6c = frame.slot_8c;
  frame.slot_70 = frame.slot_90;
  frame.slot_68 = frame.slot_88;
  frame.slot_64 = frame.slot_84;
  if (3.1415927f < frame.slot_90)
  {
    frame.slot_70 = GenSubF(frame.slot_90, 6.2831855f);
  }
  else
    if (frame.slot_90 < (-3.1415927f))
  {
    frame.slot_70 = GenAddF(frame.slot_90, 6.2831855f);
  }
  if (3.1415927f < frame.slot_8c)
  {
    frame.slot_6c = GenSubF(frame.slot_8c, 6.2831855f);
  }
  else
    if (frame.slot_8c < (-3.1415927f))
  {
    frame.slot_6c = GenAddF(frame.slot_8c, 6.2831855f);
  }
  frame.slot_b0 = frame.slot_70;
  frame.slot_a4 = frame.slot_84;
  frame.slot_a8 = frame.slot_88;
  frame.slot_ac = frame.slot_6c;
  FUN_00346918(&frame.slot_b0, &frame.slot_b0, gen_arrfloat_004ee850);
  frame.slot_b8 = value->f32_24;
  frame.slot_b4 = value->f32_28;
  frame.slot_c0 = value->f32_1c;
  frame.slot_bc = value->f32_20;
  FUN_6769_00346918(&frame.slot_c0, &frame.slot_c0, gen_arrfloat_004ee840);
  frame.slot_a0 = frame.slot_b0;
  frame.slot_9c = frame.slot_ac;
  frame.slot_98 = frame.slot_a8;
  frame.slot_94 = frame.slot_a4;
  FUN_50e3_003468d4(&frame.slot_a0, &frame.slot_a0, &frame.slot_c0);
  frame.slot_d0 = frame.slot_a0;
  frame.slot_cc = frame.slot_9c;
  frame.slot_c8 = frame.slot_98;
  frame.slot_c4 = frame.slot_94;
  frame.slot_70 = frame.slot_a0;
  frame.slot_6c = frame.slot_9c;
  frame.slot_68 = frame.slot_98;
  frame.slot_64 = frame.slot_94;
  FUN_f959_003466a0(gen_fdata_004d9d68, &frame.slot_d0);
  FUN_776c_00346890(&value->f32_1c, &value->f32_1c, &frame.slot_d0);
  frame.slot_dc = value->f32_20;
  frame.slot_d8 = value->f32_24;
  frame.slot_e0 = value->f32_1c;
  frame.slot_d4 = value->f32_28;
  FUN_003466a0(gen_fdata_004d9d68, &frame.slot_e0);
  FUN_50e3_00346890(aux_ptr, aux_ptr, &frame.slot_e0);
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

  frame.slot_30 = value2->f32_40;
  frame.slot_28 = value2->f32_48;
  frame.slot_2c = value2->f32_44;
  value2 = ((void *) value2) + 0xc0;
  frame.slot_24 = 0x3f800000;
  frame.slot_60 = 0x3f800000;
  frame.slot_4c = 0x3f800000;
  frame.slot_38 = 0x3f800000;
  frame.slot_50 = 0;
  frame.slot_40 = 0;
  frame.slot_5c = 0;
  frame.slot_3c = 0;
  frame.slot_58 = 0;
  frame.slot_48 = 0;
  frame.slot_54 = 0;
  frame.slot_44 = 0;
  frame.slot_34 = 0;
  FUN_0034a9d4(value2, &frame.slot_60);
  FUN_c667_0034b3b0(value->f32_10, value2);
  FUN_c667_0034b2e4(*aux_ptr, value2);
  return;
}
