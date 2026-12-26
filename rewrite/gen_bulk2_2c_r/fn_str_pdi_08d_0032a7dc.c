/* GT PSP EBOOT 0x0032a7dc - leaf helper */
#include "gen_bulk2_2c_r.h"

GenObj_2c_r_0032a7dc_ptr *fn_str_pdi_08d_0032a7dc(GenObj_2c_r_arg0_31e67e *object, GenObj_2c_r_arg1_9266ff *value2, u32 value3)
{
  GenFrame_0032a7dc frame;
  u32 result;
  u32 result2;
  GenObj_2c_r_0032a7dc_ptr *entry;
  s32 word;
  s32 state;
  s32 result3;
  result3 = 0x1400;
  result = gen_callee_0032a2c0(value3);
  if (value2->f_4 != 0)
  {
    result3 = ((value2->f_4 + 0xfU) & 0xfffffff0) + 0x400;
  }
  result2 = gen_callee_00476888();
  state = gen_data_005733fc + 1;
  gen_data_005733fc = state;
  gen_callee_004768a8(result2);
  gen_callee_00333640(frame.f_b0, gen_str_004b147c, state);
  while (state = gen_callee_00476a18(frame.f_b0, gt_u32_from_ptr((const void *)gen_func_0032a620), result, result3, 0, 0), state == (-1))
  {
    gen_callee_0032a064();
  }

  gen_callee_00332018(frame.f_90, 0, 0x6c);
  frame.f_90[0] = 0x6c;
  gen_callee_00476a80(state, frame.f_90);
  entry = gen_callee_0035e344(0x18);
  gen_callee_00317a0c(entry, 0);
  word = object->f_4;
  result3 = object->f_0;
  entry->f_14 = frame.f_5c;
  entry->f_4 = result3;
  entry->f_8 = word;
  entry->f_10 = frame.f_60;
  entry->f_0 = state;
  entry->f_d = 0;
  return entry;
}
