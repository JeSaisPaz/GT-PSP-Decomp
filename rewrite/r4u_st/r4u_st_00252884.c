/* GT PSP EBOOT 0x00252884 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00252884(u32 value, R4uObj_00252884_value2 *value2)
{
  R4uObj_00252884_ptr *entry;
  entry = GT_LOAD_P(R4uObj_00252884_ptr, value2->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  GT_LOAD_FN(R4uVfn_00252884_1, GT_LOAD_P(R4uVt_00252884_ptr, entry->f_0)->f_128)(value, entry, value2);
  return value;
}
