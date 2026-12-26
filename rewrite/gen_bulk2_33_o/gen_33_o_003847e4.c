/* GT PSP EBOOT 0x003847e4 - leaf helper */
#include "gen_bulk2_33_o.h"

u32 gen_33_o_003847e4(GenObj_33_o_arg0_d27990 *object, u32 value2, u32 value3)
{
  s32 state;
  state = GT_LOAD_FN(GenVfn_003847e4_1, GT_LOAD_P(GenVt_003847e4_object, object->f_0)->f_114)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  return (u8) (state != 0);
}
