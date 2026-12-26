/* GT PSP EBOOT 0x00405520 - leaf helper */
#include "gen_bulk2_3d_o.h"

u32 gen_3d_o_00405520(GenObj_3d_o_arg0_6941a7 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  s32 state;
  state = GT_LOAD_FN(GenVfn_00405520_1, GT_LOAD_P(GenVt_00405520_object, object->f_0)->f_20)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
  return (u8) (state != 0);
}
