/* GT PSP EBOOT 0x00253ad4 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00253ad4(void *value, u32 value2, u32 value3, u32 value4)
{
  R4uFrame_00253ad4 frame;
  void *handle;
  handle = r4u_callee_00257c20(0x20, 4);
  r4u_callee_00253714(handle, value2, value3, value4);
  GT_STORE_P(frame.f_30[0] , handle);
  return r4u_callee2_00257ab8(value, frame.f_30);
}
