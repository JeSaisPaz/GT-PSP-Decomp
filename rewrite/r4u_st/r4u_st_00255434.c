/* GT PSP EBOOT 0x00255434 - leaf helper */
#include "r4u_st.h"

void r4u_st_00255434(u32 value, R4uObj_00255434_value2 *value2, GT_PTR32(R4uObj_00255434_object3) *object3_slot)
{
  u64 *handle;
  R4uObj_00255434_tmp *entry;
  u64 result;
  R4uObj_00255434_object3 *object3;
  (void) value;
  handle = GT_LOAD_P(void, value2->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_00255434_tmp, value2->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab934);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  object3 = GT_LOAD_P(R4uObj_00255434_object3, *object3_slot);
  if (object3 != 0)
  {
    result = GT_LOAD_FN(R4uVfn_00255434_1, GT_LOAD_P(R4uVt_00255434_object3, object3->f_0)->f_40)(object3);
    *handle = result;
  }
  return;
}
