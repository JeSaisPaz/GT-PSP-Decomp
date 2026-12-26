/* GT PSP EBOOT 0x00252450 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252450(u32 value, R4uObj_00252450_value2 *value2)
{
  u32 result;
  R4uObj_00252450_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252450_ptr, value2->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  result = GT_LOAD_FN(R4uVfn_00252450_1, GT_LOAD_P(R4uVt_00252450_ptr, entry->f_0)->f_16c)(entry, value2);
  r4u_callee_002811cc(value, result);
  return value;
}
