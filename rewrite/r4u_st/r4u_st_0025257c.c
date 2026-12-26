/* GT PSP EBOOT 0x0025257c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0025257c(R4uObj_0025257c_value *value)
{
  R4uObj_0025257c_ptr *entry;
  entry = GT_LOAD_P(R4uObj_0025257c_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  return GT_LOAD_FN(R4uVfn_0025257c_1, GT_LOAD_P(R4uVt_0025257c_ptr, entry->f_0)->f_168)(entry);
}
