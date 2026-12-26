/* GT PSP EBOOT 0x00256544 - leaf helper */
#include "r4u_st.h"

s32 r4u_st_00256544(R4uObj_00256544_value *value, u32 value2)
{
  R4uObj_00256544_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00256544_ptr, value->f_38);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004abb04);
  }
  GT_LOAD_FN(R4uVfn_00256544_1, GT_LOAD_P(R4uVt_00256544_ptr, entry->f_0)->f_15c)(entry, 0);
  return r4u_callee_0024e824(value, value2);
}
