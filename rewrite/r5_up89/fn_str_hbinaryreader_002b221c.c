/* GT PSP EBOOT 0x002b221c - leaf helper */
#include "r5_up89.h"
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

void fn_str_hbinaryreader_002b221c(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_002b221c frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_9d3459_002b21dc(frame.f_1c, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(u8, frame.f_1c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004b0034);
    }
    gen_callee_0e5dac_0026de70(&frame.f_20, value4);
    if (((void *) (GT_LOAD_P(u8, frame.f_1c[0]) + 0x14)) != (&frame.f_20))
    {
      gen_callee_a4acde_00257ad8(GT_LOAD_P(u8, frame.f_1c[0]) + 0x14, frame.f_20);
    }
    gen_callee_3403e7_002579ec(&frame.f_20);
    gen_callee_3403e7_002579ec(frame.f_1c);
  }
  return;
}
