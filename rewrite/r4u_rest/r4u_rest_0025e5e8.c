/* GT PSP EBOOT 0x0025e5e8 - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0025e5e8(s32 value, R4uObj_0025e5e8_value2 *value2)
{
  R4uFrame_0025e5e8 frame;
  s32 state;
  u32 *handle;
  r4u_callee_00271f54(value + 8, value2);
  GT_STORE_P(frame.f_24 , r4u_arru8_00570fdc);
  r4u_callee3_002a29a0(value2, &frame.f_24);
  r4u_callee_00265654(frame.f_28, &frame.f_24);
  r4u_callee_0026623c(value + 0x14, frame.f_28);
  r4u_callee_00265d68(frame.f_28);
  if (9 < value2->f_28)
  {
    r4u_callee3_002a29a0(value2, &frame.f_24);
    r4u_callee_00265654(frame.f_2c, &frame.f_24);
    r4u_callee_0026623c(value + 0x18, frame.f_2c);
    r4u_callee_00265d68(frame.f_2c);
  }
  handle = GT_LOAD_P(void, frame.f_24) + (-0xc);
  if ((handle != r4u_arru32_00570fd0) && ((state = r4u_callee2_0035c804(GT_LOAD_P(void, frame.f_24) + (-4), 0xffffffff), state < 1)))
  {
    r4u_callee_0038142c(handle, frame.f_30);
  }
  return;
}
