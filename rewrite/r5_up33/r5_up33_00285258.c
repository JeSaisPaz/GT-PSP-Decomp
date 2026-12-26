/* GT PSP EBOOT 0x00285258 - leaf helper */
#include "r5_up33.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up33_00285258(GenObj_up33_arg0_d393c3 *object)
{
  GenFrame_00285258 frame;
  s32 state;
  u32 *handle;
  GT_STORE_P(object->f_0 , gen_tbl_004cb110);
  gen_callee_91fa8e_00284da4(object);
  if ((object->f_144 != '\0') && (object->f_138 != 0))
  {
    gen_callee_f5e29f_0035dfc0(object->f_138);
  }
  gen_callee_f9bc72_00308808(((void *) object) + 0x20);
  handle = ((void *) GT_LOAD_P(void, object->f_1c)) + (-0xc);
  if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_311373_0035c804(((void *) GT_LOAD_P(void, object->f_1c)) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(handle, frame.f_20);
  }
  gen_callee_f09ad0_0026e308(object);
  return gen_callee_5f5d22_00257c54(object, 0x148, 4);
}
