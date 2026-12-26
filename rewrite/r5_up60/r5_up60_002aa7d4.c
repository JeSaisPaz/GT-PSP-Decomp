/* GT PSP EBOOT 0x002aa7d4 - leaf helper */
#include "r5_up60.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up60_002aa7d4(GenObj_up60_arg0_fba504 *object)
{
  GenFrame_002aa7d4 frame;
  s32 state;
  u32 *handle;
  handle = (void *) (((u8 *) GT_LOAD_P(void, object->f_18)) + (-0xc));
  GT_STORE_P(object->f_0 , gen_tbl_004d15e8);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->f_18)) + (-4)), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, frame.f_20);
  }
  gen_callee_00f46b_00265d68(((void *) object) + 0x10);
  if (object->f_c != 0)
  {
    gen_callee_d11711_00257930(GT_LOAD_P(void, object->f_c_ptr));
  }
  gen_callee_f02ee0_00257b5c(object);
  return gen_callee_5f5d22_00257c54(object, 0x24, 4);
}
