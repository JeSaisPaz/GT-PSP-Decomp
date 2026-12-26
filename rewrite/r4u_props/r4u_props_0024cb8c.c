/* GT PSP EBOOT 0x0024cb8c - leaf helper */
#include "r4u_props.h"

void r4u_props_0024cb8c(R4uObj_0024cb8c_value *value)
{
  R4uFrame_0024cb8c frame;
  value->f_84 = 0;
  value->f_88 = 0;
  value->f_8c = 0;
  value->f_90 = 0;
  r4u_callee_00354874(0x8002);
  r4u_callee_00354874(2);
  r4u_callee_00350fb8(0x6d);
  r4u_callee_00354718(1.0f, 0x44);
  r4u_callee_00351aac(2, 0x8000);
  r4u_callee_00351aac(0, 1);
  r4u_callee_00351aac(1, 0);
  r4u_callee_00351aac(5, 1);
  r4u_callee_00351aac(6, 1);
  r4u_callee_00351aac(4, 1);
  r4u_callee_00351aac(3, 1);
  r4u_callee_00351b90();
  if ((*((s32 *) (GT_LOAD_P(void, r4u_ptr_004f28e8) + 0x6c))) == 0)
  {
    r4u_callee_003511d0(frame.f_20, frame.f_1c, &frame.f_18, &frame.f_14);
    value->f_7c = ((float) frame.f_18) / (*((float *) (GT_LOAD_P(void, r4u_ptr_004f28e8) + 8)));
    value->f_80 = ((float) frame.f_14) / (*((float *) (GT_LOAD_P(void, r4u_ptr_004f28e8) + 0xc)));
  }
  else
  {
    r4u_callee_003529a0();
  }
  return;
}
