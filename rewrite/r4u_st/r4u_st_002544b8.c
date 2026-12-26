/* GT PSP EBOOT 0x002544b8 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_002544b8(void *value, void *value2)
{
  R4uFrame_002544b8 frame;
  void *handle;
  handle = r4u_callee_00257c20(0x20, 4);
  r4u_callee_00254394(handle, value2);
  GT_STORE_P(frame.f_20[0] , handle);
  return r4u_callee2_00257ab8(value, frame.f_20);
}
