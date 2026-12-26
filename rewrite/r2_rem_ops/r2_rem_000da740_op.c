/* GT PSP EBOOT 0x000da740 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000da740_op(GenObj_rem_arg0_22917a *value)
{
  u8 word;
  s32 state;
  GenObj_rem_000da740_tmp2 *entry;
  s32 offset;
  s32 offset2;
  u64 result;
  s32 state2;
  offset2 = 0;
  offset = 0;
  gen_callee_e86a74_000d2fd4(value, 0, 0, 0xffffffff);
  while (1)
  {
    state2 = gen_callee_7de2b6_000d5f80(value);
    word = state2 <= offset;
    offset = offset + 1;
    if (word)
      break;
    entry = ((void *) GT_LOAD_P(GenObj_rem_000da740_tmp2, value->f_c0)) + offset2;
    gen_callee_af3c56_000da24c(value, 1, 0);
    offset2 = offset2 + 0x2f8;
    if ((entry->f_2b4 != '\0') && ((state = gen_callee_e3caa3_000e45e8(entry), state != 0)))
    {
      entry->f_2c8 = 1;
      result = gen_callee_e1e3f1_000d5c24(value, 0, *((u32 *) (((void *) value) + 0x90)), *((u32 *) (((void *) value) + 0x94)));
      entry->f_2d0 = result;
      entry->f_2b4_u8 = 0;
    }
    gen_callee_c7c5f8_000d5bbc(value, 0, 0);
  }

  if (value->f_594 != 0)
  {
    gen_callee_db3238_000e3690();
  }
  gen_callee_454700_000d81b8(value, 3);
  GT_LOAD_FN(GenVfn_000da740_1, GT_LOAD_P(GenVt_000da740_obj1, ((GenObj_rem_000da740_obj1 *) GT_LOAD_P(void, value->f_148))->f_0)->f_6c)(((GenObj_rem_000da740_obj1 *) GT_LOAD_P(void, value->f_148)));
  if (GT_LOAD_P(void, value->f_14c) == 0)
  {
    value->f_21 = 0;
  }
  else
  {
    GT_LOAD_FN(GenVfn_000da740_1, GT_LOAD_P(GenVt_000da740_obj2, ((GenObj_rem_000da740_obj2 *) GT_LOAD_P(void, value->f_14c))->f_0)->f_18)(((GenObj_rem_000da740_obj2 *) GT_LOAD_P(void, value->f_14c)));
    value->f_21 = 0;
  }
  value->f_1e = 0;
  return;
}
