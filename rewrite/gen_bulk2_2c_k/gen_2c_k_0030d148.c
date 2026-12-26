/* GT PSP EBOOT 0x0030d148 - leaf helper */
#include "gen_bulk2_2c_k.h"

s64 gen_2c_k_0030d148(s32 value)
{
  u32 state;
  s64 word;
  s64 word2;
  s32 state2;
  GenObj_2c_k_0030d148_ptr *entry;
  u32 state3;
  GenObj_2c_k_0030d148_ptr2 *entry2;
  s64 state4;
  gen_callee_00330888(gen_arru8_00543468);
  entry = GT_LOAD_P(void, gen_ptr_00543460);
  word2 = 0;
  while (1)
  {
    state = (u32) (((u64) word2) >> 0x20);
    state4 = word2;
    if (entry == 0)
      break;
    entry2 = GT_LOAD_P(GenObj_2c_k_0030d148_ptr2, entry->f_0);
    state4 = GT_LOAD_FN(GenVfn_0030d148_1, GT_LOAD_P(GenVt_0030d148_ptr2, entry2->f_0)->f_24)(entry2);
    state3 = (u32) (((u64) state4) >> 0x20);
    if (value == 0)
    {
      word = state4;
      if (state < state3)
        goto label_1;
      word = word2;
      if ((state != state3) || ((word = state4, ((u32) word2) < ((u32) state4))))
        goto label_1;
      entry = GT_LOAD_P(GenObj_2c_k_0030d148_ptr, entry->f_8);
    }
    else
    {
      state2 = GT_LOAD_FN(GenVfn_0030d148_2, GT_LOAD_P(GenVt_0030d148_ptr2, entry2->f_0)->f_1c)(entry2, value);
      word = word2;
      if (state2 == 0)
      {
        label_1:
        entry = GT_LOAD_P(GenObj_2c_k_0030d148_ptr, entry->f_8);

        word2 = word;
      }
      else
      {
        if (state4 != 0)
          break;
        entry = GT_LOAD_P(GenObj_2c_k_0030d148_ptr, entry->f_8);
      }
    }
  }

  gen_callee_00330b24(gen_arru32_00543468);
  return state4;
}
