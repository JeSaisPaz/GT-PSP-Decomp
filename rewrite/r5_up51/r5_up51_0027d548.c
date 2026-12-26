/* GT PSP EBOOT 0x0027d548 - leaf helper */
#include "r5_up51.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up51_0027d548(u32 value, u32 value2, s32 value3, u32 *object4)
{
  GenFrame_0027d548 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_73f0db_0027d0f4(frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(u8, frame.f_20[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004ad5fc);
    }
    if (object4 != ((void *) (GT_LOAD_P(u8, frame.f_20[0]) + 0x2c)))
    {
      gen_callee_421647_00257ad8(GT_LOAD_P(u8, frame.f_20[0]) + 0x2c, *object4);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
