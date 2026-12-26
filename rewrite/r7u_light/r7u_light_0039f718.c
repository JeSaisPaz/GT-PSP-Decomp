/* GT PSP EBOOT 0x0039f718 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039f718(s32 value)
{
  s32 tmp;
  tmp = 7;
  do
  {
    r7u_callee_0039f678(value);
    r7u_callee_0039f5d8(value + 0x10);
    r7u_callee_0039f4d4(value + 0x20);
    r7u_callee_0039f3d0(value + 0x30);
    r7u_callee_0039f2cc(value + 0x40);
    r7u_callee_0039f1c8(value + 0x50);
    r7u_callee_0039f0d8(value + 0x60);
    r7u_callee_0039efe8(value + 100);
    r7u_callee_0039eef8(value + 0x68);
    r7u_callee_0039ee08(value + 0x6c);
    tmp = tmp + (-1);
    r7u_callee_0039ed18(value + 0x70);
    value = value + 0x74;
  }
  while (tmp != (-1));
  if ((r7u_data_00571640 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571640), tmp != 0)))
  {
    r7u_callee_0039da10(&r7u_ptr_00571dc0, r7u_str_0049c2e4, 0x3c);
    r7u_data_00571dd0 = 8;
    GT_STORE_P(r7u_ptr_00571dc0 , &r7u_ptr_004bcb80);
    r7u_callee_0039a328();
    r7u_callee_00360494(&r7u_data_00571640);
    return;
  }
  return;
}
