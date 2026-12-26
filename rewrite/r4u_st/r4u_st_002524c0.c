/* GT PSP EBOOT 0x002524c0 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_002524c0(R4uObj_002524c0_value *value)
{
  R4uObj_002524c0_ptr *entry;
  entry = GT_LOAD_P(R4uObj_002524c0_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  return GT_LOAD_FN(R4uVfn_002524c0_1, GT_LOAD_P(R4uVt_002524c0_ptr, entry->f_0)->f_168)(entry);
}
