/* GT PSP EBOOT 0x0029caa4 - leaf helper */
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

s32 *r5_up85_0029caa4(s32 *source_object)
{
  GenFrame_0029caa4 frame;
  void *data_ptr;
  s32 status;
  void *frame_ptr;
  s32 lock_status;
  s32 match_status;
  s32 lookup_status;
  s32 branch_status;
  data_ptr = callee_00257c20(0x38, 4);
  callee_0027a914(data_ptr, gen_arru8_004f2f04);
  GT_STORE_P(frame.f_38 , data_ptr);
  callee_e7f6ce_00272ab4(source_object, &frame.f_38);
  callee_0029cdac(frame.f_2c);
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae8ac);
  }
  callee_00278e50(status, frame.f_2c);
  lock_status = *source_object;
  if (lock_status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae8ac);
  }
  callee_fedb89_00381eb8(&frame.f_30, gen_arru8_004ae8b4, &frame.f_3d);
  callee_fedb89_00381eb8(&frame.f_34, gen_arru8_004ae8b8, &frame.f_3e);
  callee_0027aad8(lock_status, frame.f_2c, &frame.f_30, &frame.f_34);
  if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((match_status = callee_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), match_status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_3f);
  }
  if (((GT_LOAD_P(u8, frame.f_30) + (-0xc)) != gen_arru8_00570fd0) && ((lookup_status = callee_0035c804(GT_LOAD_P(u8, frame.f_30) + (-4), 0xffffffff), lookup_status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_30) + (-0xc), &frame.f_40);
  }
  frame_ptr = callee_00257c20(0x38, 4);
  callee_0027a914(frame_ptr, gen_arru8_004f2fec);
  GT_STORE_P(frame.f_3c , frame_ptr);
  callee_062420_00272ab4(frame.f_28, &frame.f_3c);
  branch_status = *source_object;
  if (branch_status == 0)
  {
    callee_579d10_00257b7c(gen_str_004ae8ac, frame.f_28);
  }
  callee_00278e50(branch_status, frame.f_28);
  callee_3403e7_002579ec(frame.f_28);
  callee_3403e7_002579ec(frame.f_2c);
  return source_object;
}
