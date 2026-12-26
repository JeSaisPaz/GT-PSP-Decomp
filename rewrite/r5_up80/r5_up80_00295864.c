/* GT PSP EBOOT 0x00295864 - leaf helper */
#include "r5_up80.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up80_00295864(u32 source, u32 input, s32 target, void *payload)
{
  GenFrame_00295864 frame;
  (void) source;
  (void) input;
  if (target == 0)
  {
    callee_00294674(&frame.f_2c, gt_ptr_from_u32(input));
    if (frame.f_2c == 0)
    {
      callee_00257b7c(gen_str_004ae3cc);
    }
    GT_STORE_P(frame.f_30 , gen_tbl_004d0890);
    callee_002957d0(frame.f_2c, &frame.f_30);
    GT_STORE_P(frame.f_30 , gen_tbl_004ba7c8);
    callee_5725f3_002579ec(&frame.f_2c);
  }
  else
    if (target == 1)
  {
    callee_00294674(&frame.f_2c, gt_ptr_from_u32(input));
    if (frame.f_2c == 0)
    {
      callee_00257b7c(gen_str_004ae3cc);
    }
    GT_STORE_P(frame.f_28 , gen_tbl_004d08a8);
    callee_42f86d_00272abc(frame.f_24, payload);
    callee_002957d0(frame.f_2c, &frame.f_28);
    GT_STORE_P(frame.f_28 , gen_tbl_004d08a8);
    callee_3403e7_002579ec(frame.f_24);
    GT_STORE_P(frame.f_28 , gen_tbl_004ba7c8);
    callee_5725f3_002579ec(&frame.f_2c);
  }
  return;
}
