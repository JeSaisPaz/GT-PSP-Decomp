/* GT PSP EBOOT 0x0024dee0 - leaf helper */
#include "r4u_props.h"

void *r4u_props_0024dee0(void *value, u32 value2, R4uObj_0024dee0_value3 *value3)
{
  R4uFrame_0024dee0 frame;
  const u32 *number;
  if (value3->f_1c != 0)
  {
    number = gt_ptr_from_u32(value3->f_1c);
  }
  else
  {
    if (value3->f_18 == 0)
    {
      r4u_callee_00257b7c(r4u_str_004ab3dc);
    }
    number = gt_ptr_from_u32(((const u32 *) gt_ptr_from_u32(value3->f_18))[3]);
  }
  r4u_callee_00259ee8(frame.f_20, value2, number[0], number[1]);
  r4u_callee_00257a78(value, frame.f_20);
  r4u_callee2_002579ec(frame.f_20);
  return value;
}
