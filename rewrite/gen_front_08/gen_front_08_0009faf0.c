/* GT PSP EBOOT 0x0009faf0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009faf0(GenObj_front_08_arg0_6216ce *value)
{
  u32 result;
  result = 1;
  if (value->f_18 != 0)
  {
    result = gen_callee_92a6f0_00151380(gt_ptr_from_u32(value->f_18));
  }
  return result;
}
