/* GT PSP EBOOT 0x00251ad0 - leaf helper */
#include "r4u_st.h"

void *r4u_st_00251ad0(void *value, u32 value2, R4uObj_00251ad0_value3 *value3)
{
  R4uFrame_00251ad0 frame;
  s16 *handle;
  R4uObj_00251ad0_tmp *entry;
  (void) value2;
  handle = GT_LOAD_P(void, value3->f_1c);
  if (handle == 0)
  {
    entry = GT_LOAD_P(R4uObj_00251ad0_tmp, value3->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab6f4);
    }
    handle = GT_LOAD_P(void, entry->f_c);
  }
  r4u_callee_0026f34c(frame.f_20, (s32) (*handle));
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee_002579ec(frame.f_20);
  return value;
}
