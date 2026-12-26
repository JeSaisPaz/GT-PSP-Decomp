/* GT PSP EBOOT 0x00382254 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_00382254(GenObj_33_k_arg0_2c5194 *object)
{
  GenFrame_00382254 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_14)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004b3218);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee2_0035c804(((void *) GT_LOAD_P(void, object->f_14)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  gen_callee_002740b0(object);
  return gen_callee_00257c54(object, 0x18, 4);
}
