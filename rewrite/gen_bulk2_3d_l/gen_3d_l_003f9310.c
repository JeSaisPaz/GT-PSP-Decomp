/* GT PSP EBOOT 0x003f9310 - leaf helper */
#include "gen_bulk2_3d_l.h"

void gen_3d_l_003f9310(GenObj_3d_l_arg0_5e4e02 *object)
{
  GenFrame_003f9310 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_4)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004c9990);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, object->f_4)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(handle, frame.f_20);
  }
  return;
}
