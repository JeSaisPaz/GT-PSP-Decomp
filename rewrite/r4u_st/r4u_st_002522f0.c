/* GT PSP EBOOT 0x002522f0 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_002522f0(u32 value, R4uObj_002522f0_value2 *value2)
{
  R4uObj_002522f0_ptr *entry;
  entry = GT_LOAD_P(R4uObj_002522f0_ptr, value2->f_14);
  if (entry == 0)
  {
    r4u_callee_00257b7c(r4u_str_004ab798);
  }
  GT_LOAD_FN(R4uVfn_002522f0_1, GT_LOAD_P(R4uVt_002522f0_ptr, entry->f_0)->f_128)(value, entry, value2);
  return value;
}
