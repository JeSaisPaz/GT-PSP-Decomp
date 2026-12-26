/* GT PSP EBOOT 0x000bb978 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000bb978_op(u32 value, u32 value2_word, GenObj_rem_arg2_5d41f5 *value3)
{
  u8 value2 = (u8) value2_word;
  u8 word;
  s32 state;
  u32 word2;
  GenObj_rem_000bb978_tmp3 *entry;
  entry = GT_LOAD_P(GenObj_rem_000bb978_tmp3, value3->f_24);
  state = GT_LOAD_FN(GenVfn_000bb978_1, GT_LOAD_P(GenVt_000bb978_obj1, ((GenObj_rem_000bb978_obj1 *) GT_LOAD_P(void, value3->f_1c))->f_0)->f_24)(GT_LOAD_P(void, value3->f_1c), value, value3);
  word2 = 0;
  if (state != (-1))
  {
    if (value2 == '\0')
    {
      if (value == entry->f_15)
      {
        entry->f_20 = GenSubF(1.0f, entry->f_20);
      }
      else
      {
        entry->f_20 = GenBitsF32((u32) 0x3f800000);
      }
      word = entry->f_10_u8;
      entry->f_10 = (s8) state;
      entry->f_15 = word;
      gen_callee_bdc09c_000bb82c(value3);
      word2 = 1;
    }
    else
    {
      gen_callee_4d63a1_000bb94c(state, value3);
      word2 = 1;
    }
  }
  return word2;
}
