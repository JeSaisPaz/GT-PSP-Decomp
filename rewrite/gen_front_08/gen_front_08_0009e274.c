/* GT PSP EBOOT 0x0009e274 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009e274(GenObj_front_08_arg0_a663d4 *value)
{
  GenObj_front_08_0009e274_ptr *entry;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_front_08_0009e274_ptr *entry2;
  u32 *handle;
  gen_callee_763173_003304e0(value->f_4 + 4);
  entry = (void *) (&value->f_10);
  value->f_10 = 0;
  value->f_44 = 0;
  value->f_78 = 0;
  value->f_74 = 0;
  value->f_14 = 0;
  value->f_18 = 0;
  value->f_1c = 0;
  value->f_20 = 0;
  value->f_24 = 0;
  value->f_28 = 0;
  value->f_2c = 0;
  value->f_30 = 0;
  value->f_34 = 0;
  value->f_38 = 0;
  value->f_3c = 0;
  value->f_40 = 0;
  value->f_48 = 0;
  value->f_4c = 0;
  value->f_50 = 0;
  value->f_54 = 0;
  value->f_58 = 0;
  value->f_5c = 0;
  value->f_60 = 0;
  value->f_64 = 0;
  value->f_68 = 0;
  value->f_6c = 0;
  value->f_70 = 0;
  if (GT_LOAD_P(GenObj_front_08_0009e274_ptr, value->f_8) != 0)
  {
    entry2 = GT_LOAD_P(GenObj_front_08_0009e274_ptr, value->f_8);
    do
    {
      word = entry->f_4;
      word2 = entry->f_8;
      word3 = entry->f_c;
      entry2->f_0 = entry->f_0;
      entry = ((void *) entry) + 0x10;
      handle = ((void *) entry2) + 0x10;
      entry2->f_4 = word;
      entry2->f_8 = word2;
      entry2->f_c = word3;
      entry2 = (void *) handle;
    }
    while (((void *) entry) != ((void *) (&value->f_40)));
    *handle = entry->f_0;
  }
  return gen_callee_811320_0033057c(value->f_4 + 4);
}
