/* GT PSP EBOOT 0x0029bfd0 - leaf helper */
#include "r5_up85.h"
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

u32 r5_up85_0029bfd0(void *source, u32 input, void *target)
{
  GenFrame_0029bfd0 frame;
  void *data_ptr;
  s32 status;
  GenObj_up85_0029bfd0_ptr *node;
  void *frame_ptr;
  u8 flags;
  s32 lock_status;
  callee_fedb89_00381eb8(&frame.f_38, target, frame.f_3f);
  lock_status = callee_00265530(&frame.f_38);
  if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_40);
  }
  flags = 0;
  if (lock_status != 0)
  {
    callee_00299d14(&frame.f_34);
    callee_002692d4(frame.f_30, gen_arru8_004fb348);
    if (frame.f_34 == 0)
    {
      callee_c7890d_00257b7c(gen_str_004ae77c);
    }
    node = callee_00297d30(frame.f_34);
    data_ptr = GT_LOAD_P(void, node->f_0);
    if (data_ptr == 0)
    {
      callee_c7890d_00257b7c(gen_str_004ae784);
    }
    callee_00265b3c(frame.f_3c, target);
    callee_00277fd0(data_ptr, frame.f_30, frame.f_3c);
    callee_00265d68(frame.f_3c);
    flags = frame.f_30[0] != 0;
    if (flags)
    {
      frame_ptr = callee_c8933b_00267ffc(gt_ptr_from_u32((u32) frame.f_30[0]));
      callee_00378830(source, frame_ptr, input);
    }
    callee_5725f3_002579ec(frame.f_30);
    callee_5725f3_002579ec(&frame.f_34);
  }
  return (u8) (flags);
}
