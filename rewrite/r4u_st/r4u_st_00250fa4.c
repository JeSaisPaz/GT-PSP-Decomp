/* GT PSP EBOOT 0x00250fa4 - leaf helper */
#include "r4u_st.h"

void r4u_st_00250fa4(u32 *object)
{
  R4uFrame_00250fa4 frame;
  void *handle;
  r4u_callee2_0026572c(frame.f_28, r4u_arrs32_004f2fdc);
  r4u_callee_0026572c(frame.f_30, frame.f_28);
  handle = r4u_callee_00257c20(0x5c, 4);
  r4u_callee_00250f3c(handle, frame.f_30, 0xffffffff);
  GT_STORE_P(frame.f_2c , handle);
  r4u_callee_00257ab8(&frame.f_24, &frame.f_2c);
  r4u_callee_00265d68(frame.f_30);
  if (object != (&frame.f_24))
  {
    r4u_callee_00257ad8(object, frame.f_24);
  }
  r4u_callee_002579ec(&frame.f_24);
  r4u_callee_00265d68(frame.f_28);
  return;
}
