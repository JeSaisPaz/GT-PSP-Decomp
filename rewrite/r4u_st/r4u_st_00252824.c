/* GT PSP EBOOT 0x00252824 - leaf helper */
#include "r4u_st.h"

void r4u_st_00252824(R4uObj_00252824_value *value, u32 value2)
{
  R4uObj_00252824_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252824_ptr, value->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  GT_LOAD_FN(R4uVfn_00252824_1, GT_LOAD_P(R4uVt_00252824_ptr, entry->f_0)->f_12c)(entry, value, value2);
  return;
}
