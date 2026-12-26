/* GT PSP EBOOT 0x0009fd68 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fd68(GenObj_front_08_arg0_6216ce *value)
{
  u32 result;
  if (value->f_18 == 0)
  {
    return 0;
  }
  result = gen_callee_7725b8_00136d74(gt_ptr_from_u32(value->f_18));
  return result;
}
