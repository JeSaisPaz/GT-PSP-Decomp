/* GT PSP EBOOT 0x000c9208 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000c9208_op(GenObj_rem_arg0_d55d92 *value, GenObj_rem_arg1_c54001 *object2)
{
  s32 offset;
  GenObj_rem_000c9208_ptr *entry;
  void *handle;
  s32 state;
  s32 offset2;
  s32 word;
  offset = gen_callee_a03207_000c7430(value, 0);
  if ((((offset != 0) && (object2 != 0)) && (value->f_c != 0)) && (value->f_8 != 0))
  {
    offset2 = 0;
    (void) state;
    offset = 0;
    while (1)
    {
      entry = (void *) GT_LOAD_FN(GenVfn_000c9208_1, GT_LOAD_P(GenVt_000c9208_object2, object2->f_0)->f_18)(object2, offset2);
      word = offset;
      if (entry != 0)
      {
        state = GT_LOAD_FN(GenVfn_000c9208_2, GT_LOAD_P(GenVt_000c9208_ptr, entry->f_0)->f_5c)(entry);
        if ((state != 0) && ((word = offset + 1, offset < 4)))
        {
          handle = gen_callee_057d39_000c7360(offset);
          gen_callee_6a15ab_000c8e44(handle, object2, offset2, 6, value->f_c_u32, GT_LOAD_P(void, value->f_8_ptr));
        }
      }
      offset2 = offset2 + 1;
      if (offset2 == 4)
        break;
      (void) state;
      offset = word;
    }

  }
  return;
}
