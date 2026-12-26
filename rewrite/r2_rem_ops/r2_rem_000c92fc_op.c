/* GT PSP EBOOT 0x000c92fc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000c92fc_op(GenObj_rem_arg0_e9c697 *value, s32 value2)
{
  GenFrame_000c92fc frame;
  GenObj_rem_000c92fc_tmp *entry;
  GenObj_rem_000c92fc_tmp2 *entry2;
  GenObj_rem_000c92fc_ptr *entry3;
  GenObj_rem_000c92fc_ptr *entry4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  s32 offset;
  entry2 = ((void *) (((void *) value) + (value2 * 0x28))) + 0x30;
  offset = value2 + 1;
  if (0x23 < (value2 + 1))
  {
    offset = value2 + (-0x23);
  }
  entry = ((void *) (((void *) value) + (offset * 0x28))) + 0x30;
  frame.f_88 = entry2->f_8;
  frame.f_84 = entry2->f_c;
  frame.f_80 = entry2->f_10;
  frame.f_7c = entry->f_8;
  frame.f_78 = entry->f_c;
  frame.f_74 = entry->f_10;
  frame.f_70 = entry->f_14;
  frame.f_6c = entry->f_18;
  frame.f_68 = entry->f_1c;
  if (value2 == 0x46)
  {
    frame.f_94 = frame.f_7c;
    frame.f_90 = frame.f_78;
    frame.f_8c = frame.f_74;
    gen_callee_f13ed3_00346a68(&frame.f_94, &frame.f_94, &frame.f_88);
    frame.f_58 = frame.f_94;
    frame.f_54 = frame.f_90;
    frame.f_50 = frame.f_8c;
  }
  else
  {
    frame.f_a0 = frame.f_88;
    frame.f_9c = frame.f_84;
    frame.f_98 = frame.f_80;
    gen_callee_f13ed3_00346a68(&frame.f_a0, &frame.f_a0, &frame.f_7c);
    frame.f_58 = frame.f_a0;
    frame.f_54 = frame.f_9c;
    frame.f_50 = frame.f_98;
  }
  fvalue = (float) gen_callee_5996a8_00346720(&frame.f_58);
  gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue)), &frame.f_58);
  fvalue2 = (float) gen_callee_5996a8_00346720(&frame.f_70);
  gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue2)), &frame.f_70);
  gen_callee_77015a_003469d0(&frame.f_4c, &frame.f_70, &frame.f_58);
  frame.f_64 = frame.f_4c;
  offset = value2 * 0x24;
  frame.f_60 = frame.f_48;
  entry3 = ((void *) value) + offset + 0x640;
  frame.f_5c = frame.f_44;
  fvalue3 = (float) gen_callee_5996a8_00346720(&frame.f_64);
  entry4 = ((void *) value) + offset + 0x64c;
  gen_callee_5bf273_003465e8(GenDivF(1.0f, GenSqrtF(fvalue3)), &frame.f_64);
  frame.f_b8 = frame.f_64;
  frame.f_b0 = frame.f_5c;
  frame.f_b4 = frame.f_60;
  gen_callee_5bf273_003465e8(value->f_604, &frame.f_b8);
  frame.f_ac = frame.f_88;
  frame.f_a8 = frame.f_84;
  frame.f_a4 = frame.f_80;
  gen_callee_f13ed3_00346a68(&frame.f_ac, &frame.f_ac, &frame.f_b8);
  entry3->f_4 = frame.f_a8;
  entry3->f_0 = frame.f_ac;
  entry3->f_8 = frame.f_a4;
  frame.f_d0 = frame.f_64;
  frame.f_cc = frame.f_60;
  frame.f_c8 = frame.f_5c;
  gen_callee_5bf273_003465e8(value->f_604, &frame.f_d0);
  frame.f_c4 = frame.f_88;
  frame.f_c0 = frame.f_84;
  frame.f_bc = frame.f_80;
  gen_callee_dd9125_00346a34(&frame.f_c4, &frame.f_c4, &frame.f_d0);
  entry4->f_4 = frame.f_c0;
  entry4->f_0 = frame.f_c4;
  entry4->f_8 = frame.f_bc;
  *((u32 *) (((void *) value) + offset + 0x658)) = *((u32 *) (((void *) (((void *) value) + (value2 * 0x28))) + 0x58));
  return;
}
