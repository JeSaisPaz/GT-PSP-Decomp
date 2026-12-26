/* GT PSP EBOOT 0x002ce30c - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_002ce30c(GenObj_r6_sample_arg0_d1d71d *value, u32 value2)
{
  GenFrame_002ce30c frame;
  value->f_78 = value2;
  value->f_70 = 5.0f;
  value->f_60 = 1.0f;
  value->f_64 = 1.0f;
  value->f_74 = 1.0f;
  value->f_5a = 0;
  value->f_5b = 0;
  value->f_5c = 0;
  value->f_68 = 0;
  value->f_6c = 0;
  gen_callee_002d1ebc(&frame.f_3c);
  value->f_20 = 0;
  value->f_24 = 35786000.0f;
  value->f_28 = 0;
  value->f_2c = 0;
  value->f_34 = 0;
  value->f_30 = 0;
  value->f_38 = 0;
  value->f_40 = 0;
  value->f_3c = 0;
  value->f_54 = 0;
  value->f_44 = frame.f_3c;
  value->f_48 = frame.f_38;
  value->f_50 = 1.0f;
  value->f_4c = 0;
  value->f_14 = 0;
  value->f_58 = 0;
  value->f_59 = 0;
  return;
}
