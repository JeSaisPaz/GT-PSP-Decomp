/* GT PSP EBOOT 0x00252784 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252784(u32 value, R4uObj_00252784_value2 *value2, u32 value3)
{
  R4uObj_00252784_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252784_ptr, value2->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  GT_LOAD_FN(R4uVfn_00252784_1, GT_LOAD_P(R4uVt_00252784_ptr, entry->f_0)->f_130)(value, entry, value2, value3);
  return value;
}
