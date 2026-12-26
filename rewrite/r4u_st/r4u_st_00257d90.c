/* GT PSP EBOOT 0x00257d90 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00257d90(void)
{
  R4uFrame_00257d90 frame;
  void *handle;
  R4uObj_00257d90_ptr *entry;
  s32 state;
  void *handle2;
  R4uObj_00257d90_tmp4 *entry2;
  u32 *handle3;
  frame.f_2c[0] = r4u_callee_0032a6dc();
  handle = r4u_callee_00257c88();
  r4u_callee_003304e0(handle);
  entry = r4u_callee_0041acc0(r4u_arru8_004fb120, frame.f_2c);
  if (((void *) entry) != r4u_arru32_004fb124)
  {
    entry2 = GT_LOAD_P(R4uObj_00257d90_tmp4, entry->f_14);
    if (entry2 != 0)
    {
      handle3 = GT_LOAD_P(void, entry2->f_4) + (-0xc);
      if ((handle3 != r4u_arru32_00570fd0) && ((state = r4u_callee3_0035c804(GT_LOAD_P(void, entry2->f_4) + (-4), 0xffffffff), state < 1)))
      {
        r4u_callee_0038142c(handle3, frame.f_30);
      }
      r4u_callee_00360654(entry2);
    }
    handle2 = r4u_callee_0035b444(entry, r4u_arru8_004fb124);
    r4u_callee_00331254(handle2, 0x18, 4);
    r4u_data_004fb134 = r4u_data_004fb134 + (-1);
  }
  return r4u_callee_0033057c(handle);
}
