/* GT PSP EBOOT 0x0028e850 - leaf helper */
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

u32 r5_up39_0028e850(u8 *object, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0028e850 frame;
  (void) value2;
  (void) value3;
  gen_callee_84706e_0028e548(&frame.f_2c, gt_ptr_from_u32(value2));
  gen_callee_37ec42_0028e548(frame.f_28, value4);
  gen_callee_be5e01_00281b1c(&frame.f_30, frame.f_2c != frame.f_28[0]);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_30);
  }
  gen_callee_3403e7_002579ec(&frame.f_30);
  gen_callee_5725f3_002579ec(frame.f_28);
  return gen_callee_5725f3_002579ec(&frame.f_2c);
}
