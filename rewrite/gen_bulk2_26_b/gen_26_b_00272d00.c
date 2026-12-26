/* GT PSP EBOOT 0x00272d00 - leaf helper */
#include "gen_bulk2_26_b.h"

u8 *gen_26_b_00272d00(GenObj_26_b_arg0_aef70a *object, u32 value2)
{
  s32 state;
  u8 *handle;
  state = GT_LOAD_FN(GenVfn_00272d00_1, GT_LOAD_P(GenVt_00272d00_object, object->f_0)->f_78)(object, gt_ptr_from_u32(value2));
  if (state == 0)
  {
    state = GT_LOAD_FN(GenVfn_00272d00_2, GT_LOAD_P(GenVt_00272d00_object, object->f_0)->f_90)(object);
    if (state == 0)
    {
      handle = GT_LOAD_P(void, gen_ptr_004db804);
    }
    else
    {
      handle = GT_LOAD_P(void, gen_ptr_004db7c8);
    }
  }
  else
  {
    handle = GT_LOAD_P(void, gen_ptr_004db7cc);
  }
  return handle;
}
