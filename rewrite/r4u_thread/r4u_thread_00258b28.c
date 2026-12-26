/* GT PSP EBOOT 0x00258b28 - leaf helper */
#include "r4u_thread.h"

void *r4u_thread_00258b28(void)
{
  R4uFrame_00258b28 frame;
  void *handle;
  R4uObj_00258b28_ptr *entry;
  R4uObj_00258b28_tmp2 *entry2;
  void *handle2;
  frame.f_30 = r4u_callee_0032a6dc();
  handle = r4u_callee_00257c88();
  r4u_callee_003304e0(handle);
  entry = r4u_callee_0041acc0(r4u_arru8_004fb120, &frame.f_30);
  if (((void *) entry) == r4u_arru32_004fb124)
  {
    handle2 = r4u_callee_0035e344(8);
    r4u_callee_002a0294(handle2);
    entry = r4u_callee_0041ad14(r4u_arru8_004fb120, &frame.f_30);
    if ((((void *) entry) == r4u_arru32_004fb124) || (frame.f_30 < ((s32) entry->f_10)))
    {
      frame.f_2c[0] = frame.f_30;
      frame.f_2c[1] = 0;
      entry2 = r4u_callee_0041aeec(r4u_arru8_004fb120, entry, frame.f_2c);
      GT_STORE_P(entry2->f_14 , handle2);
    }
    else
    {
      GT_STORE_P(entry->f_14 , handle2);
    }
  }
  else
  {
    handle2 = GT_LOAD_P(void, entry->f_14);
  }
  r4u_callee_0033057c(handle);
  return handle2;
}
