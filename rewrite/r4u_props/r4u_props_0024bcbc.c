/* GT PSP EBOOT 0x0024bcbc - leaf helper */
#include "r4u_props.h"

s32 r4u_props_0024bcbc(R4uObj_0024bcbc_value *value, u32 value2)
{
  R4uFrame_0024bcbc frame;
  u16 result;
  r4u_callee_0038fcd8(value, value2, frame.f_20);
  value->f_4 = 0;
  value->f_5 = 0;
  value->f_6 = 0;
  value->f_7 = 0;
  value->f_8 = 0;
  value->f_c = 0;
  result = r4u_callee_0024b580();
  value->f_10 = result;
  value->f_12 = 0;
  return result;
}
