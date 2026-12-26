/* GT PSP EBOOT 0x003a2470 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

void gen_38_b_nt_003a2470(GenObj_38_b_nt_arg0_aff849 *value, u32 value2, u32 value3)
{
  s32 state;
  u32 state2;
  GenObj_38_b_nt_003a2470_ptr *entry;
  GenObj_38_b_nt_003a2470_tmp3 *entry2;
  u32 offset;
  (void) value2;
  gen_callee_003529a0();
  gen_callee_003526bc(value->f_8);
  entry2 = (void *) GT_LOAD_P(void, value->f_8_ptr);
  state2 = 0;
  do
  {
    offset = state2;
    entry = GT_LOAD_P(GenObj_38_b_nt_003a2470_ptr, entry2->f_48);
    if (entry == 0)
    {
      if (GT_LOAD_P(GenObj_38_b_nt_GenObjNest_003a2470_1, entry2->f_40) == 0)
      {
        label_1:
        gen_callee_00352940();

        return;
      }
      state2 = (u32) GT_LOAD_P(GenObj_38_b_nt_GenObjNest_003a2470_1, entry2->f_40)->f_10;
    }
    else
    {
      state2 = GT_LOAD_FN(GenVfn_003a2470_1, GT_LOAD_P(GenVt_003a2470_ptr, entry->f_0)->f_48)(entry);
    }
    if (state2 <= offset)
      goto label_1;
    entry2 = (void *) GT_LOAD_P(void, value->f_8_ptr);
    state = gen_callee2_00080d6c(entry2, offset);
    state2 = offset + 1;
    if (state != 0)
    {
      gen_callee_002f6208(value->f_10, value3, 0, offset, value->f_14);
      entry2 = (void *) GT_LOAD_P(void, value->f_8_ptr);
    }
  }
  while (1);
}
