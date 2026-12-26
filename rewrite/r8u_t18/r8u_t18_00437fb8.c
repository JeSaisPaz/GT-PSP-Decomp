/* GT PSP EBOOT 0x00437fb8 - leaf helper */
#include "r8u_t18.h"

void r8u_t18_00437fb8(GenObj_t18_arg0_2c5194 *object)
{
  GenFrame_00437fb8 frame;
  s32 state;
  u32 *handle;
  handle = GT_LOAD_P(void, object->f_14) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004d1e58);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(void, object->f_14) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004d1e30);
  gen_callee_002579ec(((void *) object) + 0xc);
  gen_callee_00257b5c(object);
  return;
}
