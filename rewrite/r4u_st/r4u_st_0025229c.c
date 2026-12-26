/* GT PSP EBOOT 0x0025229c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0025229c(R4uObj_0025229c_value *value)
{
  R4uFrame_0025229c frame;
  R4uObj_0025229c_ptr *entry;
  frame.f_20[0] = 0;
  entry = GT_LOAD_P(R4uObj_0025229c_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  GT_LOAD_FN(R4uVfn_0025229c_1, GT_LOAD_P(R4uVt_0025229c_ptr, entry->f_0)->f_158)(entry, frame.f_20);
  return ~frame.f_20[0];
}
