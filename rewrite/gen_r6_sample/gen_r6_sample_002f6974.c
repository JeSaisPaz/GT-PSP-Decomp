/* GT PSP EBOOT 0x002f6974 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r6_sample_002f6974(GenObj_r6_sample_arg0_4469e5 *value, GenObj_r6_sample_arg1_421ef6 *object2)
{
  s32 word;
  s32 word2;
  float fvalue;
  gen_callee_0034ece4(((void *) value) + 0x2c, value->f_10, value->f_14, value->f_18, value->f_1c);
  GT_STORE_P(object2->f_0 , ((void *) value) + 0x2c);
  word2 = value->f_4;
  word = value->f_8;
  fvalue = value->f_dc;
  object2->f_4 = value->f_d8;
  object2->f_10 = (float) word;
  object2->f_8 = fvalue;
  object2->f_c = (float) word2;
  return;
}
