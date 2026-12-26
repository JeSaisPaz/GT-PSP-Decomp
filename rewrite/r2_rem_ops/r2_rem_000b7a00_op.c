/* GT PSP EBOOT 0x000b7a00 - leaf helper */
#include "r2_rem_ops.h"

s32 r2_rem_000b7a00_op(u32 value, GenObj_rem_arg1_84a103 *value2)
{
  s32 state;
  GenObj_rem_000b7a00_ptr *entry;
  GenObj_rem_000b7a00_tmp2 *entry2;
  s32 state2;
  s32 state3;
  state2 = -1;
  entry2 = GT_LOAD_P(GenObj_rem_000b7a00_tmp2, value2->f_24);
  entry = GT_LOAD_P(GenObj_rem_000b7a00_ptr, value2->f_1c);
  if (5.0f < entry2->f_58)
  {
    state2 = GT_LOAD_FN(GenVfn_000b7a00_1, GT_LOAD_P(GenVt_000b7a00_ptr, entry->f_0)->f_28)(entry, value);
    state3 = GT_LOAD_FN(GenVfn_000b7a00_1, GT_LOAD_P(GenVt_000b7a00_ptr, entry->f_0)->f_28)(entry, state2);
    if ((-1) < state3)
    {
      state2 = state3;
    }
  }
  state3 = -1;
  if (5.0f < entry2->f_5c)
  {
    state3 = GT_LOAD_FN(GenVfn_000b7a00_1, GT_LOAD_P(GenVt_000b7a00_ptr, entry->f_0)->f_2c)(entry, value);
    state = GT_LOAD_FN(GenVfn_000b7a00_1, GT_LOAD_P(GenVt_000b7a00_ptr, entry->f_0)->f_2c)(entry, state3);
    if ((-1) < state)
    {
      state3 = state;
    }
  }
  if (entry2->f_13 == '\x01')
  {
    if ((-1) < state2)
    {
      return state2;
    }
  }
  else
  {
    if ((entry2->f_13 == '\x02') && ((-1) < state3))
    {
      return state3;
    }
    if ((((-1) < state2) && (entry2->f_96 != '\x03')) && (entry2->f_12 != '\x02'))
    {
      return state2;
    }
  }
  state2 = -1;
  if ((-1) < state3)
  {
    if (entry2->f_96 == '\x04')
    {
      return -1;
    }
    state2 = state3;
    if (entry2->f_12 == '\x01')
    {
      state2 = -1;
    }
  }
  return state2;
}
