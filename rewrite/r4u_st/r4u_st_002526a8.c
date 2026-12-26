/* GT PSP EBOOT 0x002526a8 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_002526a8(R4uObj_002526a8_value *value, u32 value2)
{
  R4uObj_002526a8_ptr *entry;
  entry = GT_LOAD_P(R4uObj_002526a8_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  return GT_LOAD_FN(R4uVfn_002526a8_1, GT_LOAD_P(R4uVt_002526a8_ptr, entry->f_0)->f_13c)(entry, value, value2);
}
