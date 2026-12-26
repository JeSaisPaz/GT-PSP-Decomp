/* GT PSP EBOOT 0x00285448 - leaf helper */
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

void r5_up33_00285448(GenObj_up33_arg0_d73f6d *object, s32 value2)
{
  u32 result;
  gen_callee_22ae3c_0026d9f0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004cb110);
  GT_STORE_P(object->f_1c , gen_arru8_00570fdc);
  gen_callee_a77384_00308c04(((void *) object) + 0x20);
  object->f_138 = value2;
  object->f_13c = 0;
  object->f_140 = 0;
  object->f_144 = 0;
  if (value2 == 0)
  {
    result = gen_callee_9b0e71_0036061c(0x1000);
    object->f_144 = 1;
    object->f_138 = result;
  }
  return;
}
