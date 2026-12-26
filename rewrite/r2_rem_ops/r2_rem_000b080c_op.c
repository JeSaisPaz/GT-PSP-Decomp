/* GT PSP EBOOT 0x000b080c - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000b080c_op(GenObj_rem_GenObjNest_000b080c_1 *value, GenObj_rem_arg1_4f752a *object2)
{
  GenObj_rem_000b080c_tmp *entry;
  u32 word;
  entry = GT_LOAD_P(GenObj_rem_000b080c_tmp, value->f_28);
  word = 2;
  object2->f_0 = r2_bits_f32(entry->f_28);
  object2->f_4 = r2_bits_f32(entry->f_2c);
  object2->f_8 = r2_bits_f32(entry->f_24);
  object2->f_c = r2_bits_f32(entry->f_30);
  if (entry->f_3a == '\0')
  {
    word = (u32) (entry->f_38 != 0);
  }
  object2->f_10 = word;
  object2->f_14 = r2_bits_f32(entry->f_a8);
  object2->f_18 = r2_bits_f32(entry->f_34);
  return 1;
}
