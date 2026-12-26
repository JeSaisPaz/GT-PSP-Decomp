/* GT PSP EBOOT 0x0029be54 - leaf helper */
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

u32 r5_up85_0029be54(u32 *source_object, void *source)
{
  GenFrame_0029be54 frame;
  void *data_ptr;
  s32 status;
  GenObj_up85_0029be54_ptr *node;
  u32 outcome;
  s32 lock_status;
  callee_fedb89_00381eb8(&frame.f_34, source, frame.f_3f);
  lock_status = callee_00265530(&frame.f_34);
  if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((status = callee_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), status < 1)))
  {
    callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
  }
  outcome = 0;
  if (lock_status != 0)
  {
    callee_00299d14(&frame.f_30);
    callee_00272aa0(frame.f_2c);
    if (frame.f_30 == 0)
    {
      callee_c7890d_00257b7c(gen_str_004ae77c);
    }
    node = callee_00297d30(frame.f_30);
    data_ptr = GT_LOAD_P(void, node->f_0);
    if (data_ptr == 0)
    {
      callee_c7890d_00257b7c(gen_str_004ae784);
    }
    callee_00265b3c(frame.f_38, source);
    callee_00277fd0(data_ptr, frame.f_2c, frame.f_38);
    callee_00265d68(frame.f_38);
    if (frame.f_2c[0] == 0)
    {
      outcome = 0;
    }
    else
    {
      outcome = callee_00294330();
      lock_status = callee_00272f20(frame.f_2c[0], outcome);
      outcome = 0;
      if (lock_status != 0)
      {
        callee_00294674(&frame.f_3c, frame.f_2c);
        if (source_object != (&frame.f_3c))
        {
          callee_a4acde_00257ad8(source_object, frame.f_3c);
        }
        callee_3403e7_002579ec(&frame.f_3c);
        outcome = 1;
      }
    }
    callee_5725f3_002579ec(frame.f_2c);
    callee_5725f3_002579ec(&frame.f_30);
  }
  return outcome;
}
