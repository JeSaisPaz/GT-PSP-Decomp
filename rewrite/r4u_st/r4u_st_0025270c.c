/* GT PSP EBOOT 0x0025270c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0025270c(R4uObj_0025270c_value *value, u32 value2, u32 value3)
{
  R4uObj_0025270c_ptr *entry;
  entry = GT_LOAD_P(R4uObj_0025270c_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  return GT_LOAD_FN(R4uVfn_0025270c_1, GT_LOAD_P(R4uVt_0025270c_ptr, entry->f_0)->f_134)(entry, value, value2, value3);
}
