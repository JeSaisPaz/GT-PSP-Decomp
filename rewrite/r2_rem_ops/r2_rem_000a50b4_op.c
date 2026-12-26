/* GT PSP EBOOT 0x000a50b4 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000a50b4_op(GenObj_rem_arg0_26cee2 *value, GenObj_rem_arg1_6e7c1a *object2, s32 value3)
{
  u32 word;
  u32 word2;
  value = ((void *) (((void *) value) + (GenSrem(value3, 4) * 0x18))) + 0x30;
  word2 = value->f_14;
  word = value->f_10;
  object2->f_0 = value->f_c;
  object2->f_4 = word;
  object2->f_8 = word2;
  object2->f_c = value->f_18;
  return;
}
