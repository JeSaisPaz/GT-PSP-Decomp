/* GT PSP EBOOT 0x000e4184 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000e4184_op(GenObj_rem_arg0_486ade *object)
{
  s8 state;
  GenObj_rem_000e4184_ptr *entry;
  s32 offset;
  GenObj_rem_000e4184_ptr2 *entry2;
  entry2 = (void *) GT_LOAD_P(void, object->f_c_ptr);
  state = object->f_11;
  while (state != '\0')
  {
    gen_callee_1bd57e_0032a2b8(1000);
    state = object->f_11;
  }

  object->f_2d8 = 0xffffffff;
  object->f_8 = 9;
  offset = 0;
  object->f_2dc = 0xffffffff;
  object->f_2c4 = 3;
  object->f_2bc = 0xffffffff;
  object->f_2a0 = 0xff;
  object->f_17 = 1;
  object->f_0 = 0xffffffff;
  object->f_2e0 = 0;
  object->f_13 = 0;
  object->f_14 = 0;
  object->f_15 = 1;
  object->f_1fc = 0xffffffff;
  object->f_c = 0;
  object->f_4 = 3;
  object->f_10 = 0;
  object->f_12 = 0;
  object->f_1c = 0;
  object->f_19 = 0;
  object->f_2e4 = 0;
  object->f_24 = 0;
  object->f_28 = 0;
  object->f_20 = 0xffff;
  object->f_2c = 0;
  object->f_2b7 = 0;
  object->f_2b8 = 0xffffffff;
  object->f_2c0 = 0;
  object->f_2a1 = 0;
  object->f_2a2 = 0;
  object->f_16 = 0;
  entry = (void *) object;
  do
  {
    offset = offset + 1;
    entry->f_2a4 = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset != 3);
  gen_callee_d458f3_000cda90(((void *) object) + 0x30);
  if (entry2 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000e4184_1, GT_LOAD_P(GenVt_000e4184_ptr2, entry2->f_0)->f_d0)(entry2);
  return;
}
