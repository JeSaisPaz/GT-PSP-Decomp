/* GT PSP EBOOT 0x00383c10 - leaf helper */
#include "gen_bulk2_33_m.h"

u32 gen_33_m_00383c10(GenObj_33_m_arg0_a40489 *object)
{
  GenFrame_00383c10 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_44)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004b48a8);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, object->f_44)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  gen_callee_00383b60(((void *) object) + 0x2c, object->f_34);
  gen_callee_00383ab0(((void *) object) + 0x14, object->f_1c);
  gen_callee_002740b0(object);
  return gen_callee_00257c54(object, 0x48, 4);
}
