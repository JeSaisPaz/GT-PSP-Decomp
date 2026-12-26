/* GT PSP EBOOT 0x0009c90c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009c90c(GenObj_front_08_arg0_016b0a *value, u32 value2)
{
  GenFrame_0009c90c frame;
  GenObj_front_08_0009c90c_tmp *entry;
  GenObj_front_08_0009c90c_tmp *entry2;
  float fvalue;
  entry = GT_LOAD_P(GenObj_front_08_0009c90c_tmp, value->f_8);
  frame.f_54 = entry->f_28;
  entry2 = GT_LOAD_P(GenObj_front_08_0009c90c_tmp, value->f_c);
  frame.f_50 = entry->f_2c;
  fvalue = value->f_14;
  frame.f_4c = entry->f_30;
  frame.f_30[0] = value2;
  gen_callee_5bf273_003465e8(value->f_10, &frame.f_54);
  frame.f_60 = entry2->f_28;
  frame.f_5c = entry2->f_2c;
  frame.f_58 = entry2->f_30;
  gen_callee_5bf273_003465e8(fvalue, &frame.f_60);
  frame.f_48 = frame.f_54;
  frame.f_44 = frame.f_50;
  frame.f_40 = frame.f_4c;
  gen_callee_dd9125_00346a34(&frame.f_48, &frame.f_48, &frame.f_60);
  gen_callee_9c8c15_003a9adc(frame.f_30, &frame.f_48);
  return;
}
