/* GT PSP EBOOT 0x002539fc - leaf helper */
#include "r4u_st.h"

void r4u_st_002539fc(R4uObj_002539fc_value *value)
{
  R4uFrame_002539fc frame;
  if (value->f_1c == 0)
  {
    r4u_callee_00272aa0(frame.f_28);
    r4u_callee2_00252824(value, frame.f_28);
    r4u_callee_002579ec(frame.f_28);
  }
  r4u_callee3_00257ab8(&frame.f_2c, r4u_arrs32_004f2ed8);
  if ((((void *) value) + 0x14) != (&frame.f_2c))
  {
    r4u_callee_00257ad8(((void *) value) + 0x14, frame.f_2c);
  }
  r4u_callee_002579ec(&frame.f_2c);
  r4u_callee3_00257ab8(&frame.f_30, r4u_arrs32_004f2ed8);
  if ((((void *) value) + 0x18) != (&frame.f_30))
  {
    r4u_callee_00257ad8(((void *) value) + 0x18, frame.f_30);
  }
  r4u_callee_002579ec(&frame.f_30);
  value->f_1c_u32 = 0;
  r4u_callee_00273ff8(value);
  return;
}
