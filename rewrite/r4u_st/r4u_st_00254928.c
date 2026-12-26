/* GT PSP EBOOT 0x00254928 - leaf helper */
#include "r4u_st.h"

void r4u_st_00254928(R4uObj_00254928_value *value, u32 value2)
{
  R4uObj_00254928_ptr *entry;
  entry = (void *) GT_LOAD_P(void, value->f_38_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(R4uVfn_00254928_1, GT_LOAD_P(R4uVt_00254928_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2));
  }
  value->f_38 = value2;
  return;
}
