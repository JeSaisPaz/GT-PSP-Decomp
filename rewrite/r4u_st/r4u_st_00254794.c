/* GT PSP EBOOT 0x00254794 - leaf helper */
#include "r4u_st.h"

void r4u_st_00254794(R4uObj_00254794_value *value, u32 value2, void *value3, s32 value4)
{
  u32 state;
  s32 offset;
  R4uObj_00254794_ptr *entry;
  u32 state2;
  entry = GT_LOAD_P(R4uObj_00254794_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  state = GT_LOAD_FN(R4uVfn_00254794_1, GT_LOAD_P(R4uVt_00254794_ptr, entry->f_0)->f_120)(entry);
  if (state <= value2)
  {
    return;
  }
  entry = GT_LOAD_P(R4uObj_00254794_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  state2 = GT_LOAD_FN(R4uVfn_00254794_1, GT_LOAD_P(R4uVt_00254794_ptr, entry->f_0)->f_120)(entry);
  if (state2 < (value2 + value4))
  {
    entry = GT_LOAD_P(R4uObj_00254794_ptr, value->f_14);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab798);
      offset = 0;
    }
    else
    {
      (void) offset;
    }
    value4 = GT_LOAD_FN(R4uVfn_00254794_1, GT_LOAD_P(R4uVt_00254794_ptr, entry->f_0)->f_120)(entry);
    value4 = value4 - value2;
    offset = value->f_1c;
  }
  else
  {
    offset = value->f_1c;
  }
  if (offset == 0)
  {
    if (GT_LOAD_P(R4uObjNest_00254794_1, value->f_18) == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab7a0);
      offset = 0;
    }
    else
    {
      offset = GT_LOAD_P(R4uObjNest_00254794_1, value->f_18)->f_c;
    }
  }
  r4u_callee3_00375a88(offset + value2, value3, value4);
  return;
}
