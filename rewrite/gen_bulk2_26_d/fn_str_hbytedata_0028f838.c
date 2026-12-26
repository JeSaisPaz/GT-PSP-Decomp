/* GT PSP EBOOT 0x0028f838 - leaf helper */
#include "gen_bulk2_26_d.h"

s32 fn_str_hbytedata_0028f838(GenObj_26_d_arg0_febcc7 *value, s32 value2, s32 value3)
{
  u32 state;
  GenObj_26_d_0028f838_ptr *entry;
  u32 state2;
  s32 offset;
  s32 offset2;
  if (value3 != 0)
  {
    state2 = value->f_24_u32;
    offset2 = 0;
    do
    {
      entry = GT_LOAD_P(GenObj_26_d_0028f838_ptr, value->f_20);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004ae0a0);
      }
      state = GT_LOAD_FN(GenVfn_0028f838_1, GT_LOAD_P(GenVt_0028f838_ptr, entry->f_0)->f_d8)(entry);
      entry = GT_LOAD_P(GenObj_26_d_0028f838_ptr, value->f_20);
      if (state2 < state)
      {
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004ae0a0);
        }
        GT_LOAD_FN(GenVfn_0028f838_2, GT_LOAD_P(GenVt_0028f838_ptr, entry->f_0)->f_e0)(entry, value->f_24_u32, value2, 1);
        offset = value->f_24;
      }
      else
      {
        if (entry == 0)
        {
          gen_callee_00257b7c(gen_str_004ae0a0);
        }
        gen_callee_00290a28(entry, value2, 1);
        offset = value->f_24;
      }
      offset2 = offset2 + 1;
      value2 = value2 + 1;
      state2 = offset + 1;
      value->f_24_u32 = state2;
    }
    while (value3 != offset2);
  }
  return value3;
}
