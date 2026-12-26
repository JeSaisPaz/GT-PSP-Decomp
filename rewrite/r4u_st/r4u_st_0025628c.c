/* GT PSP EBOOT 0x0025628c - leaf helper */
#include "r4u_st.h"

void r4u_st_0025628c(u32 value, R4uObj_0025628c_value2 *value2, GT_PTR32(R4uObj_0025628c_object3) *object3_slot)
{
  u8 result;
  u8 *handle;
  R4uObj_0025628c_tmp *entry;
  R4uObj_0025628c_object3 *object3;
  (void) value;
  handle = GT_LOAD_P(void, value2->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_0025628c_tmp, value2->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aba9c);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  object3 = GT_LOAD_P(R4uObj_0025628c_object3, *object3_slot);
  if (object3 != 0)
  {
    result = GT_LOAD_FN(R4uVfn_0025628c_1, GT_LOAD_P(R4uVt_0025628c_object3, object3->f_0)->f_34)(object3);
    *handle = result;
  }
  return;
}
