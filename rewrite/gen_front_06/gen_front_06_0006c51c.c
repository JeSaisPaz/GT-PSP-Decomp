/* GT PSP EBOOT 0x0006c51c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006c51c(float fvalue, float fvalue2, float fvalue3, GenObj_front_06_arg3_ec4871 *value4)
{
  GenObj_front_06_0006c51c_tmp *entry;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  entry = GT_LOAD_P(GenObj_front_06_0006c51c_tmp, value4->f_c);
  word2 = entry->f_30;
  word3 = entry->f_34;
  word = entry->f_38;
  word4 = entry->f_3c;
  gen_callee_3edcba_0034b174(GenMulF(fvalue2, 0.017453292f), entry);
  gen_callee_7f307d_0034b47c(GenMulF(fvalue3, 0.017453292f), GT_LOAD_P(GenObj_front_06_0006c51c_tmp, value4->f_c));
  gen_callee_493d73_0034b2e4(GenMulF(fvalue, 0.017453292f), GT_LOAD_P(GenObj_front_06_0006c51c_tmp, value4->f_c));
  entry = GT_LOAD_P(GenObj_front_06_0006c51c_tmp, value4->f_c);
  entry->f_30 = word2;
  entry->f_34 = word3;
  entry->f_38 = word;
  entry->f_3c = word4;
  return;
}
