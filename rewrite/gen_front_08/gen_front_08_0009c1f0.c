/* GT PSP EBOOT 0x0009c1f0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009c1f0(GenObj_front_08_arg0_1af962 *value, GenObj_front_08_arg1_600614 *object2, s32 value3)
{
  GenObj_front_08_0009c1f0_tmp *entry;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  entry = ((void *) GT_LOAD_P(GenObj_front_08_0009c1f0_tmp, value->f_8)) + (value3 * 0x18);
  word = entry->f_d8;
  word2 = entry->f_dc;
  word3 = entry->f_e0;
  word4 = entry->f_e4;
  word5 = entry->f_e8;
  object2->f_14 = entry->f_ec;
  object2->f_0 = word;
  object2->f_4 = word2;
  object2->f_8 = word3;
  object2->f_c = word4;
  object2->f_10 = word5;
  return;
}
