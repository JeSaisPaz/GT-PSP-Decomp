/* GT PSP EBOOT 0x00254458 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00254458(void *value, void *value2)
{
  R4uFrame_00254458 frame;
  void *handle;
  handle = r4u_callee_00257c20(0x20, 4);
  r4u_callee_00254394(handle, value2);
  GT_STORE_P(frame.f_20[0] , handle);
  return r4u_callee2_00257ab8(value, frame.f_20);
}
