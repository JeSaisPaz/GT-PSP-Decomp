/* GT PSP EBOOT 0x002df828 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002df828(u32 value, GenObj_2c_d_arg1_a2e6de *value2)
{
  GenObj_2c_d_002df828_tmp *entry;
  GenObj_2c_d_002df828_tmp2 *entry2;
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  result = value2->f_4;
  state = value2->f_8;
  result3 = value2->f_10;
  result2 = value2->f_c;
  gen_callee_002df604(value, result);
  entry = gen_callee_002d81cc(state);
  if (entry != 0)
  {
    entry = gen_callee_002d7fe0(state, result2, result3);
    if (entry != 0)
    {
      entry2 = gen_callee_002df158(value, result, 0, (s32) entry->f_8, (s32) entry->f_a);
      if (entry2 != 0)
      {
        entry2->f_18 = (s16) state;
        entry2->f_1e = (s16) result2;
        entry2->f_20 = (s16) result3;
        GT_STORE_P(entry2->f_14 , entry);
        GT_STORE_P(entry2->f_40 , ((void *) entry) + 0x14);
        result = entry->f_10;
        GT_STORE_P(entry2->f_48 , ((void *) entry) + 0x14);
        entry2->f_44 = result;
        return;
      }
    }
    if ((-1) < state)
    {
      gen_callee_002d8230(state);
    }
  }
  return;
}
