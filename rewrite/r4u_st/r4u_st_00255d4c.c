/* GT PSP EBOOT 0x00255d4c - leaf helper */
#include "r4u_st.h"

void *r4u_st_00255d4c(void *value, u32 value2, R4uObj_00255d4c_value3 *value3)
{
  R4uFrame_00255d4c frame;
  float *handle;
  R4uObj_00255d4c_tmp *entry;
  (void) value2;
  handle = GT_LOAD_P(void, value3->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_00255d4c_tmp, value3->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004aba24);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  r4u_callee_00283eec(frame.f_20, *handle);
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee_002579ec(frame.f_20);
  return value;
}
