/* GT PSP EBOOT 0x00252358 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252358(R4uObj_00252358_value *value)
{
  s32 state;
  u32 word;
  R4uObj_00252358_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252358_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  state = GT_LOAD_FN(R4uVfn_00252358_1, GT_LOAD_P(R4uVt_00252358_ptr, entry->f_0)->f_160)(entry);
  word = 0;
  if (state == 0)
  {
    entry = GT_LOAD_P(R4uObj_00252358_ptr, value->f_14);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab798);
    }
    state = GT_LOAD_FN(R4uVfn_00252358_1, GT_LOAD_P(R4uVt_00252358_ptr, entry->f_0)->f_164)(entry);
    word = 1;
    if (state != 0)
    {
      word = 0;
    }
  }
  return word;
}
