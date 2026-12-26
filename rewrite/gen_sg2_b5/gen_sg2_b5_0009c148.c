/* GT PSP EBOOT 0x0009c148 - leaf helper */
#include "gen_sg2_b5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b5_0009c148(GenObj_sg2_b5_arg0_40ce24 *value, GenObj_sg2_b5_arg1_c76783 *object2, s32 value3)
{
  GenObj_sg2_b5_0009c148_tmp2 *entry;
  GenObj_sg2_b5_0009c148_tmp2 *entry2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  s32 offset;
  offset = (GenSrem(value3, 4) * 0x10) + 0x130;
  entry = (void *) (GT_LOAD_P(u8, value->f_c) + offset);
  entry2 = (void *) (GT_LOAD_P(u8, value->f_8) + offset);
  fvalue2 = entry2->f_c;
  fvalue = entry->f_c;
  fvalue4 = entry2->f_10;
  fvalue3 = entry->f_10;
  object2->f_0 = GenAddF(GenMulF(entry2->f_8, value->f_10), GenMulF(entry->f_8, value->f_14));
  object2->f_4 = GenAddF(GenMulF(fvalue2, value->f_10), GenMulF(fvalue, value->f_14));
  object2->f_8 = GenAddF(GenMulF(fvalue4, value->f_10), GenMulF(fvalue3, value->f_14));
  return;
}
