/* GT PSP EBOOT 0x00251420 - leaf helper */
#include "r4u_st.h"

void *r4u_st_00251420(void *value, R4uObj_00251420_value2 *value2, R4uObj_00251420_value3 *value3)
{
  R4uFrame_00251420 frame;
  R4uObj_00251420_tmp *entry;
  s32 state;
  entry = 0;
  state = value2->f_38;
  if ((state != 0) && ((entry = GT_LOAD_P(R4uObj_00251420_tmp, value3->f_1c), entry == 0)))
  {
    entry = GT_LOAD_P(R4uObj_00251420_tmp, value3->f_18);
    if (entry == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab634);
      state = value2->f_38;
    }
    entry = GT_LOAD_P(R4uObj_00251420_tmp, entry->f_c);
  }
  r4u_callee_002910d0(frame.f_20, entry, state, 0x10);
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee_002579ec(frame.f_20);
  return value;
}
