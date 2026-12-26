/* GT PSP EBOOT 0x003822d8 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_003822d8(GenObj_33_k_arg0_2c5194 *object)
{
  GenFrame_003822d8 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_14)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004b3218);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee2_0035c804(((void *) GT_LOAD_P(void, object->f_14)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  return gen_callee_002740b0(object);
}
