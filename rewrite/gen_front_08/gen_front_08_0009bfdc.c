/* GT PSP EBOOT 0x0009bfdc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009bfdc(GenObj_front_08_arg0_a21b57 *value, GenObj_front_08_arg1_d0ad12 *object2)
{
  GenObj_front_08_0009bfdc_tmp *entry;
  GenObj_front_08_0009bfdc_tmp *entry2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  entry = GT_LOAD_P(GenObj_front_08_0009bfdc_tmp, value->f_8);
  entry2 = GT_LOAD_P(GenObj_front_08_0009bfdc_tmp, value->f_c);
  fvalue = value->f_14;
  fvalue2 = value->f_10;
  fvalue9 = entry->f_b4;
  fvalue10 = entry2->f_b4;
  fvalue8 = entry->f_a4;
  fvalue7 = entry2->f_a4;
  fvalue6 = entry->f_a8;
  fvalue5 = entry2->f_a8;
  fvalue4 = entry->f_ac;
  fvalue3 = entry2->f_ac;
  fvalue12 = entry->f_b0;
  fvalue11 = entry2->f_b0;
  object2->f_0 = GenAddF(GenMulF(fvalue2, entry->f_a0), GenMulF(fvalue, entry2->f_a0));
  object2->f_14 = GenAddF(GenMulF(fvalue2, fvalue9), GenMulF(fvalue, fvalue10));
  object2->f_4 = GenAddF(GenMulF(fvalue2, fvalue8), GenMulF(fvalue, fvalue7));
  object2->f_8 = GenAddF(GenMulF(fvalue2, fvalue6), GenMulF(fvalue, fvalue5));
  object2->f_c = GenAddF(GenMulF(fvalue2, fvalue4), GenMulF(fvalue, fvalue3));
  object2->f_10 = GenAddF(GenMulF(fvalue2, fvalue12), GenMulF(fvalue, fvalue11));
  return;
}
