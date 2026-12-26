/* GT PSP EBOOT 0x002525c0 - leaf helper */
#include "r4u_st.h"

void r4u_st_002525c0(R4uObj_002525c0_value *value, u32 value2, u32 value3)
{
  R4uObj_002525c0_ptr *entry;
  entry = GT_LOAD_P(R4uObj_002525c0_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  GT_LOAD_FN(R4uVfn_002525c0_1, GT_LOAD_P(R4uVt_002525c0_ptr, entry->f_0)->f_144)(entry, value, value2, value3);
  return;
}
