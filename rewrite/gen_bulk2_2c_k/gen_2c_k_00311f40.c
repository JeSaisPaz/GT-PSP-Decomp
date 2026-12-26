/* GT PSP EBOOT 0x00311f40 - leaf helper */
#include "gen_bulk2_2c_k.h"

void *gen_2c_k_00311f40(u32 value, GenObj_2c_k_arg1_cd63f9 *object2)
{
  GenObj_2c_k_00311f40_tmp *entry;
  u32 word;
  u32 word2;
  (void) value;
  entry = gen_callee_00311ebc(value);
  if (entry != 0)
  {
    entry->f_128 = 0;
    word2 = object2->f_4;
    word = object2->f_0;
    entry->f_10c = 1;
    entry->f_120 = word;
    entry->f_124 = word2;
    entry->f_7c = 0;
  }
  return entry;
}
