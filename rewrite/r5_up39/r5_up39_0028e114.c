/* GT PSP EBOOT 0x0028e114 - leaf helper */
#include "r5_up39.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up39_0028e114(GenObj_up39_arg0_1180e7 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value3;
  object->f_0 = value2;
  object->f_4 = value4;
  object->f_8 = value5;
  object->f_c = value6;
  object->f_10 = 0;
  return gt_ptr_from_u32(gen_callee_237b7c_0028e0e0(object));
}
