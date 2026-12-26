/* GT PSP EBOOT 0x002b0698 - leaf helper */
#include "r5_up87.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 r5_up87_002b0698(GenObj_up87_arg0_b80767 *object)
{
  GenFrame_002b0698 frame;
  s32 state;
  u32 *handle;
  handle = (void *) (((u8 *) GT_LOAD_P(void, object->f_24)) + (-0xc));
  GT_STORE_P(object->f_0 , gen_tbl_004d0a58);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->f_24)) + (-4)), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, frame.f_20);
  }
  gen_callee_a6cea5_0031a9f0(((void *) object) + 0x14);
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x28, 4);
}
