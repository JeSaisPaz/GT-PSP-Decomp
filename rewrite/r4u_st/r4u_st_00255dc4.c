/* GT PSP EBOOT 0x00255dc4 - leaf helper */
#include "r4u_st.h"

void r4u_st_00255dc4(u32 value, R4uObj_00255dc4_value2 *value2, GT_PTR32(R4uObj_00255dc4_object3) *object3_slot)
{
  float *handle;
  R4uObj_00255dc4_tmp *entry;
  float fvalue;
  R4uObj_00255dc4_object3 *object3;
  (void) value;
  handle = GT_LOAD_P(void, value2->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_00255dc4_tmp, value2->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aba24);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  object3 = GT_LOAD_P(R4uObj_00255dc4_object3, *object3_slot);
  if (object3 != 0)
  {
    fvalue = GT_LOAD_FN(R4uVfn_00255dc4_1, GT_LOAD_P(R4uVt_00255dc4_object3, object3->f_0)->f_54)(object3);
    *handle = fvalue;
  }
  return;
}
