/* GT PSP EBOOT 0x001b0008 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_c2r3_sample_001b0008(GenObj_c2r3_sample_arg0_d1ff77 *object)
{
  GenFrame_001b0008 frame;
  s32 state;
  u32 *handle;
  GT_STORE_P(object->f_0 , gen_tbl_004b7320);
  GT_STORE_P(object->f_38 , gen_tbl_004b7578);
  gen_callee_00344804(((void *) object) + 0x120);
  gen_callee_002579ec(((void *) object) + 0x11c);
  handle = ((void *) GT_LOAD_P(void, object->f_118)) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, object->f_118)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  return gen_callee_001fe98c(object);
}
