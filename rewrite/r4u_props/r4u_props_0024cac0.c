/* GT PSP EBOOT 0x0024cac0 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024cac0(R4uObj_0024cac0_value *value, u32 value2, u32 value3)
{
  R4uFrame_0024cac0 frame;
  s32 state;
  r4u_callee3_0024c634(value2, value3, &frame.f_20, frame.f_1c);
  if ((value->f_84 != frame.f_20) || (value->f_88 != frame.f_1c[0]))
  {
    value->f_84 = frame.f_20;
    value->f_88 = frame.f_1c[0];
    r4u_callee_003504b0(r4u_arru8_004f2930, r4u_arru8_0048a8d0, frame.f_20, frame.f_1c[0]);
  }
  state = r4u_callee_0024c328(value2, value3);
  if (state != value->f_8c)
  {
    value->f_8c = state;
    r4u_callee_00350694(state, r4u_arru8_004f2930);
    r4u_callee_00351b90();
  }
  return;
}
