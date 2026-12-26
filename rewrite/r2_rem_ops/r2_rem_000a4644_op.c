/* GT PSP EBOOT 0x000a4644 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000a4644_op(GenObj_rem_arg0_caab86 *value, GenObj_rem_arg1_b293d0 *object2)
{
  GenObj_rem_000a4644_tmp *entry;
  u32 word;
  u32 word2;
  u32 word3;
  entry = GT_LOAD_P(GenObj_rem_000a4644_tmp, value->f_8);
  word = entry->f_9c;
  word2 = entry->f_a0;
  word3 = entry->f_a4;
  object2->f_c = entry->f_a8;
  object2->f_0 = word;
  object2->f_4 = word2;
  object2->f_8 = word3;
  return;
}
