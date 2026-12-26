/* GT PSP EBOOT 0x000716c8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_06_000716c8(GenObj_front_06_arg0_cad208 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  s32 offset;
  offset = GT_LOAD_FN(GenVfn_000716c8_1, GT_LOAD_P(GenVt_000716c8_object, object->f_0)->f_20)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7);
  return offset + 1;
}
