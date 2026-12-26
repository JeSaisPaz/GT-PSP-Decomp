/* GT PSP EBOOT 0x001d04ec - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001d04ec(GenObj_c2r3_sample_arg0_30b5b8 *value, GenObj_c2r3_sample_arg1_368096 *object2, float fvalue3)
{
  GenFrame_001d04ec frame;
  s32 state;
  u32 *handle;
  GT_STORE_P(frame.f_20 , frame.f_2f);
  GT_STORE_P(frame.f_28 , gen_arru8_00570fdc);
  frame.f_24 = 0xffffffff;
  GT_STORE_P(frame.f_2c , gen_tbl_004c99c0);
  GT_LOAD_FN(GenVfn_001d04ec_1, GT_LOAD_P(GenVt_001d04ec_object2, object2->f_0)->f_8)(object2, &frame.f_2c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  handle = ((void *) GT_LOAD_P(void, frame.f_28)) + (-0xc);
  GT_STORE_P(frame.f_2c , gen_tbl_004c9990);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, frame.f_28)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, &frame.f_30);
  }
  value->f_14c = (value->f_14c & 0xfffffff7) | ((frame.f_2f[0] & 1) << 3);
  return;
}
