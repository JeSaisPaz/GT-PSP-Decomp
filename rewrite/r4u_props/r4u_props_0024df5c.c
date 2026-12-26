/* GT PSP EBOOT 0x0024df5c - leaf helper */
#include "r4u_props.h"

void r4u_props_0024df5c(u32 value, R4uObj_0024df5c_value2 *value2, GT_PTR32(R4uObj_0024df5c_object3) *object3_slot)
{
  u64 *handle;
  R4uObj_0024df5c_tmp *entry;
  R4uObj_0024df5c_object3 *object3;
  u64 result;
  (void) value;
  handle = GT_LOAD_P(void, value2->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_0024df5c_tmp, value2->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab3dc);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  object3 = GT_LOAD_P(R4uObj_0024df5c_object3, *object3_slot);
  if (object3 != 0)
  {
    result = GT_LOAD_FN(R4uVfn_0024df5c_1, GT_LOAD_P(R4uVt_0024df5c_object3, object3->f_0)->f_50)(object3);
    *handle = result;
  }
  return;
}
