/* GT PSP EBOOT 0x00354b5c - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00354b5c(GenObj_33_e_arg0_419949 *value)
{
  u32 state;
  u32 state2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  fvalue7 = value->f_c8;
  fvalue5 = value->f_138;
  fvalue8 = value->f_13c;
  fvalue6 = fvalue7 * fvalue5;
  fvalue2 = fvalue7 * value->f_cc;
  fvalue4 = (fvalue7 * fvalue8) - fvalue6;
  fvalue = (fvalue6 + (fvalue7 * fvalue8)) * gen_data_004b21f0;
  fvalue3 = fvalue4 * gen_data_004b21f0;
  value->f_178 = fvalue4;
  value->f_118 = fvalue3;
  value->f_128 = fvalue2 + fvalue;
  value->f_188 = fvalue6 + fvalue2;
  if (fvalue5 < 0.0f)
  {
    fvalue5 = 0.0f;
  }
  else
    if (gen_data_004b21f4 < fvalue5)
  {
    fvalue5 = gen_data_004b21f4;
  }
  fvalue5 = fvalue5 * fvalue7;
  if (fvalue5 < gen_data_004b21f8)
  {
    state2 = (u32) fvalue5;
  }
  else
  {
    state2 = ((s32) (fvalue5 - gen_data_004b21f8)) | 0x80000000;
  }
  fvalue5 = 0.0f;
  if ((fvalue8 < 0.0f) || ((fvalue5 = gen_data_004b21f4, gen_data_004b21f4 < fvalue8)))
  {
    fvalue8 = fvalue5;
  }
  fvalue8 = fvalue8 * fvalue7;
  if (fvalue8 < gen_data_004b21f8)
  {
    state = (u32) fvalue8;
  }
  else
  {
    state = ((s32) (fvalue8 - gen_data_004b21f8)) | 0x80000000;
  }
  if (state2 < state)
  {
    value->f_d6 = (s16) state2;
    value->f_d8 = (s16) state;
  }
  else
  {
    value->f_d6 = (s16) state;
    value->f_d8 = (s16) state2;
  }
  value->f_6c = value->f_6c | 0x20;
  return;
}
