/* GT PSP EBOOT 0x003ba958 - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_003ba958_tmp *gen_38_e_003ba958(u32 value, u32 value2, GenObj_38_e_arg2_d3c606 *value3)
{
  u8 word;
  GenObj_38_e_003ba958_tmp *entry;
  GenObj_38_e_003ba958_tmp2 *entry2;
  u32 word2;
  u32 word3;
  u32 word4;
  (void) value;
  entry = gen_callee_00331da0(0x28);
  if ((((void *) entry) + 8) != 0)
  {
    gen_callee_0039032c(((void *) entry) + 8, value3);
    entry2 = GT_LOAD_P(GenObj_38_e_003ba958_tmp2, value3->f_8);
    entry->f_c = value3->f_4;
    GT_STORE_P(entry->f_10 , entry2);
    if (entry2 != 0)
    {
      entry2->f_8 = entry2->f_8 + 1;
    }
    word2 = value3->f_10;
    word3 = value3->f_14;
    word4 = value3->f_18;
    word = value3->f_c;
    entry->f_24 = value3->f_1c;
    entry->f_14 = word;
    entry->f_18 = word2;
    entry->f_1c = word3;
    entry->f_20 = word4;
  }
  gen_callee_00358078(entry, value2);
  return entry;
}
