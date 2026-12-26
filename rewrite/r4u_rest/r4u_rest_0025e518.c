/* GT PSP EBOOT 0x0025e518 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0025e518(s32 value, u32 value2)
{
  R4uFrame_0025e518 frame;
  s32 state;
  u32 *handle;
  GT_STORE_P(frame.f_28[0] , r4u_arru8_00570fdc);
  r4u_callee2_002a29a0(value2, frame.f_28);
  r4u_callee_00265654(frame.f_2c, frame.f_28);
  r4u_callee_0026623c(value + 8, frame.f_2c);
  r4u_callee_00265d68(frame.f_2c);
  r4u_callee2_00271f54(value + 0xc, value2);
  handle = GT_LOAD_P(void, frame.f_28[0]) + (-0xc);
  if ((handle != r4u_arru32_00570fd0) && ((state = r4u_callee2_0035c804(GT_LOAD_P(void, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(handle, frame.f_30);
  }
  return;
}
