/* GT PSP EBOOT 0x002cdd70 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cdd70(GenObj_2c_a_arg0_dc9614 *value, u32 value2, u32 value3, u32 value4)
{
  u32 result;
  result = 0;
  if (GT_LOAD_P(GenObj_2c_a_GenObjNest_002cdd70_1, value->f_78) != 0)
  {
    result = gen_callee_002d250c(GT_LOAD_P(GenObj_2c_a_GenObjNest_002cdd70_1, value->f_78)->f_29c, ((void *) value) + 0x44, gt_ptr_from_u32(value2), value3, value4, gt_u32_from_ptr(GT_LOAD_P(GenObj_2c_a_GenObjNest_002cdd70_1, value->f_78)));
  }
  return result;
}
