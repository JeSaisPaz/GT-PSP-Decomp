/* GT PSP EBOOT 0x000b03e8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000b03e8_op(GenObj_rem_arg0_6c3459 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  (void) value2;
  u32 result;
  if ((value->f_4 != 0) && (value->f_8 != 0))
  {
    if (value->f_c == 0)
    {
      return 0;
    }
    if (value->f_10 == 0)
    {
      return 0;
    }
    if (value->f_18 == 0)
    {
      return 0;
    }
    if (value->f_1c == 0)
    {
      return 0;
    }
    if (value->f_20 == 0)
    {
      return 0;
    }
    if (value->f_28 == 0)
    {
      return 0;
    }
    if (value->f_2c == 0)
    {
      return 0;
    }
    if (value->f_30 != 0)
    {
      result = GT_LOAD_FN(GenVfn_000b03e8_1, GT_LOAD_P(GenVt_000b03e8_obj1, ((GenObj_rem_000b03e8_obj1 *) GT_LOAD_P(void, value->f_38))->f_0)->f_18)(((GenObj_rem_000b03e8_obj1 *) GT_LOAD_P(void, value->f_38)), ((void *) value) + 0x4, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
      return result;
    }
  }
  return 0;
}
