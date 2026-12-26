/* GT PSP EBOOT 0x0029c27c - leaf helper */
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

u32 r5_up85_0029c27c(float *source_object, void *source)
{
  GenFrame_0029c27c frame;
  void *data_ptr;
  s32 status;
  GenObj_up85_0029c27c_ptr *node;
  u8 flags;
  float fvalue;
  s32 lock_status;
  callee_fedb89_00381eb8(&frame.f_38, source, frame.f_3f);
  lock_status = callee_00265530(&frame.f_38);
  if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_40);
  }
  flags = 0;
  if (lock_status != 0)
  {
    callee_00299d14(&frame.f_34);
    callee_00283eec(frame.f_30, 0.0f);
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
    callee_00265b3c(frame.f_3c, source);
    callee_00277fd0(data_ptr, frame.f_30, frame.f_3c);
    callee_00265d68(frame.f_3c);
    flags = frame.f_30[0] != 0;
    if (flags)
    {
      fvalue = callee_733304_00283824(gt_ptr_from_u32(frame.f_30[0]));
      *source_object = fvalue;
    }
    callee_5725f3_002579ec(frame.f_30);
    callee_5725f3_002579ec(&frame.f_34);
  }
  return (u8) (flags);
}
