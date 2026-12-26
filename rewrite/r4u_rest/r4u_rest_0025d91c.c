/* GT PSP EBOOT 0x0025d91c - leaf helper */
#include "r4u_rest.h"

u32 r4u_rest_0025d91c(R4uObj_0025d91c_value *value, u32 value2)
{
  u32 result;
  result = r4u_callee_002a24dc(gt_ptr_from_u32(value2));
  value->f_8 = result;
  return (u8) (result);
}
