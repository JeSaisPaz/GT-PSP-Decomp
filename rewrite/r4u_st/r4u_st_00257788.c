/* GT PSP EBOOT 0x00257788 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00257788(u32 *object)
{
  R4uFrame_00257788 frame;
  void *handle;
  r4u_callee3_00257ab8(frame.f_2c, r4u_arrs32_004f2ed8);
  handle = r4u_callee_00257c20(0x44, 4);
  r4u_callee_0025770c(handle, frame.f_2c, 0);
  GT_STORE_P(frame.f_30 , handle);
  r4u_callee_00257ab8(frame.f_28, &frame.f_30);
  if (object != frame.f_28)
  {
    r4u_callee_00257ad8(object, frame.f_28[0]);
  }
  r4u_callee_002579ec(frame.f_28);
  return r4u_callee_002579ec(frame.f_2c);
}
