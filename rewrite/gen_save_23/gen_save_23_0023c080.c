/* GT PSP EBOOT 0x0023c080 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_0023c080(GenObj_save_23_arg0_e70c97 *object)
{
  GenFrame_0023c080 frame;
  s32 state;
  u32 *handle;
  handle = ((void *) GT_LOAD_P(void, object->f_108)) + (-0xc);
  GT_STORE_P(object->f_0 , gen_tbl_004cd2a0);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, object->f_108)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, frame.f_20);
  }
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x10c, 4);
}
