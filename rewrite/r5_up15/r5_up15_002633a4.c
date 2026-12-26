/* GT PSP EBOOT 0x002633a4 - leaf helper */
#include "r5_up15.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u32 r5_up15_002633a4(GenObj_up15_arg0_7c3ddb *object)
{
  GenFrame_002633a4 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_8)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004ceea8);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, object->f_8)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, frame.f_20);
  }
  GT_STORE_P(object->f_0 , gen_tbl_004cf638);
  return gen_callee_74315b_00257b84(object, 0xc);
}
