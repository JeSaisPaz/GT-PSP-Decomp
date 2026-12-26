/* GT PSP EBOOT 0x0025ce5c - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025ce5c(R4uObj_0025ce5c_value *value)
{
  R4uFrame_0025ce5c frame;
  void *handle;
  handle = &value->f_18;
  r4u_callee_00273ff8(value);
  r4u_callee2_00257ab8(frame.f_20, r4u_arrs32_004f2ed8);
  if ((((void *) value) + 0x14) != frame.f_20)
  {
    r4u_callee_00257ad8(((void *) value) + 0x14, frame.f_20[0]);
  }
  r4u_callee2_002579ec(frame.f_20);
  r4u_callee_0041b510(handle);
  GT_STORE_P(value->f_18 , handle);
  GT_STORE_P(value->f_1c , handle);
  return;
}
