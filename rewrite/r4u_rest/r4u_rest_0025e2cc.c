/* GT PSP EBOOT 0x0025e2cc - leaf helper */
#include "r4u_rest.h"

void r4u_rest_0025e2cc(s32 value, R4uObj_0025e2cc_value2 *value2)
{
  R4uFrame_0025e2cc frame;
  s32 state;
  u32 *handle;
  if (value2->f_28 < 6)
  {
    GT_STORE_P(frame.f_38 , r4u_arru8_00570fdc);
    r4u_callee3_002a29a0(value2, &frame.f_38);
    r4u_callee_00265654(frame.f_3c, &frame.f_38);
    r4u_callee_00271bdc(frame.f_34, frame.f_3c);
    r4u_callee_00271d88(value + 8, frame.f_34);
    r4u_callee_00271a88(frame.f_34);
    r4u_callee_00265d68(frame.f_3c);
    handle = GT_LOAD_P(void, frame.f_38) + (-0xc);
    if ((handle != r4u_arru32_00570fd0) && ((state = r4u_callee2_0035c804(GT_LOAD_P(void, frame.f_38) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(handle, frame.f_40);
    }
  }
  else
  {
    r4u_callee4_00271f54(value + 8, value2, value, r4u_arru8_00570fdc);
  }
  return;
}
