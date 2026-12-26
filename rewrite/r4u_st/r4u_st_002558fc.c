/* GT PSP EBOOT 0x002558fc - leaf helper */
#include "r4u_st.h"

void r4u_st_002558fc(u32 value, R4uObj_002558fc_value2 *value2, GT_PTR32(R4uObj_002558fc_object3) *object3_slot)
{
  u32 *handle;
  u32 result;
  R4uObj_002558fc_tmp2 *entry;
  R4uObj_002558fc_object3 *object3;
  (void) value;
  handle = GT_LOAD_P(void, value2->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_002558fc_tmp2, value2->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab9ac);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  object3 = GT_LOAD_P(R4uObj_002558fc_object3, *object3_slot);
  if (object3 != 0)
  {
    result = GT_LOAD_FN(R4uVfn_002558fc_1, GT_LOAD_P(R4uVt_002558fc_object3, object3->f_0)->f_3c)(object3);
    *handle = result;
  }
  return;
}
