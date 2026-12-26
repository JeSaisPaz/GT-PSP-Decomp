/* GT PSP EBOOT 0x000db4f8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000db4f8_op(GenObj_rem_arg0_93febb *object)
{
  s8 state;
  s32 state2;
  GenObj_rem_000db4f8_tmp2 *entry;
  GenObj_rem_000db4f8_tmp3 *entry2;
  s32 result;
  u64 result2;
  result = object->f_0;
  entry = GT_LOAD_P(GenObj_rem_000db4f8_tmp2, object->f_4);
  entry2 = ((void *) GT_LOAD_P(GenObj_rem_000db4f8_tmp3, entry->f_c0)) + (result * 0x2f8);
  state = entry2->f_11;
  while (state != '\0')
  {
    state2 = gen_callee_fe5f67_00316844();
    if (state2 != 0)
    {
      return;
    }
    gen_callee_1bd57e_0032a2b8(500);
    state = entry2->f_11;
  }

  while (1)
  {
    state2 = gen_callee_e33902_0033053c(((void *) entry) + 0xf0);
    if (state2 != 0)
    {
      GT_LOAD_FN(GenVfn_000db4f8_1, GT_LOAD_P(GenVt_000db4f8_obj1, ((GenObj_rem_000db4f8_obj1 *) GT_LOAD_P(void, entry->f_148))->f_0)->f_2c)(((GenObj_rem_000db4f8_obj1 *) GT_LOAD_P(void, entry->f_148)));
      gen_callee_a875ed_003304e0(((void *) entry) + 0xc8);
      entry2->f_2c8 = 3;
      result2 = gen_callee_e1e3f1_000d5c24(entry, 0, *((u32 *) (((void *) entry) + 0x90)), *((u32 *) (((void *) entry) + 0x94)));
      entry2->f_2d0 = result2;
      entry2->f_2b4 = 0;
      gen_callee_bdf83c_0033057c(((void *) entry) + 0xc8);
      if (entry->f_14c != 0)
      {
        gen_callee_93fe5d_000f4a20(entry->f_14c, result);
      }
      gen_callee_bdf83c_0033057c(((void *) entry) + 0xf0);
      return;
    }
    state2 = gen_callee_fe5f67_00316844();
    if (state2 != 0)
      break;
    gen_callee_1bd57e_0032a2b8(500);
  }

  return;
}
