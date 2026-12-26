/* GT PSP EBOOT 0x003549a0 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_003549a0(GenObj_33_e_arg0_3c871f *value)
{
  float word;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  word = gen_data_004b21ec;
  fvalue = ((float) ((s32) value->f_136)) * gen_data_004b21e4;
  fvalue5 = ((float) ((s32) value->f_134)) * gen_data_004b21e4;
  fvalue2 = ((float) ((s32) (((u32) value->f_ae) + (value->f_132 * 0x10)))) * gen_data_004b21e0;
  fvalue3 = ((float) ((s32) (((u32) value->f_ac) + (value->f_130 * 0x10)))) * gen_data_004b21e0;
  fvalue4 = ((float) ((s32) value->f_136)) * gen_data_004b21e8;
  value->f_6c = value->f_6c | 0x18;
  value->f_114 = fvalue4;
  value->f_120 = fvalue3 + fvalue5;
  value->f_124 = fvalue2 + fvalue;
  value->f_174 = word;
  value->f_110 = fvalue5;
  value->f_170 = word;
  value->f_180 = 0;
  value->f_184 = 0;
  return;
}
