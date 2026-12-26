/* GT PSP EBOOT 0x002b0000 - leaf helper */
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

void r5_up87_002b0000(u8 *object, u32 value2, s32 value3)
{
  GenFrame_002b0000 frame;
  u32 result;
  (void) value2;
  if (value3 == 0)
  {
    gen_callee_ff7eb5_002affc0(frame.f_1c, gt_ptr_from_u32(value2));
    if (frame.f_1c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004afd40);
    }
    result = gen_callee_ac6344_002afdf0(frame.f_1c[0]);
    gen_callee_be5e01_00281b1c(&frame.f_20, result);
    if (((void *) object) != (&frame.f_20))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_20);
    }
    gen_callee_3403e7_002579ec(&frame.f_20);
    gen_callee_5725f3_002579ec(frame.f_1c);
  }
  return;
}
