/* GT PSP EBOOT 0x00254518 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00254518(R4uObj_00254518_value *value)
{
  s32 offset;
  R4uObj_00254518_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00254518_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  offset = GT_LOAD_FN(R4uVfn_00254518_1, GT_LOAD_P(R4uVt_00254518_ptr, entry->f_0)->f_120)(entry);
  return (offset + 0xfU) & 0xfffffff0;
}
