/* GT PSP EBOOT 0x00007184 - leaf helper */
#include "gen_sg2_b1.h"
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

void gen_sg2_b1_00007184(GenObj_sg2_b1_arg0_5dff86 *value, u32 value2, u32 value3)
{
  GenFrame_00007184 frame;
  u32 word;
  GenObj_sg2_b1_00007184_tmp2 *entry;
  s32 offset;
  void *handle;
  u32 word2;
  (void) value2;
  offset = 0;
  entry = (void *) value;
  do
  {
    offset = offset + 1;
    entry->f_c = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset != 4);
  gen_callee_542f2a_00165244(&frame.f_34, value3);
  gen_callee_3403e7_002579ec(&frame.f_34);
  value->f_c = frame.f_34;
  gen_callee_7fecae_00265b3c(frame.f_38, gen_str_00494400);
  gen_callee_75f6cf_00165160(frame.f_30);
  gen_callee_1fe7e3_fix8a3883_00277fd0(gt_ptr_from_u32(frame.f_34), frame.f_30, frame.f_38);
  word = frame.f_30[0];
  gen_callee_3403e7_002579ec(frame.f_30);
  value->f_10 = word;
  gen_callee_00f46b_00265d68(frame.f_38);
  handle = (void *) GT_LOAD_P(void, value->f_10_ptr);
  gen_callee_7fecae_00265b3c(frame.f_3c, gen_str_00494408);
  gen_callee_75f6cf_00165160(frame.f_30);
  gen_callee_79bfe2_00277fd0(handle, frame.f_30, frame.f_3c);
  word2 = frame.f_30[0];
  gen_callee_3403e7_002579ec(frame.f_30);
  value->f_14 = word2;
  gen_callee_00f46b_00265d68(frame.f_3c);
  gen_callee_7fecae_00265b3c(frame.f_40, gen_str_00494410);
  gen_callee_75f6cf_00165160(frame.f_30);
  gen_callee_79bfe2_00277fd0(handle, frame.f_30, frame.f_40);
  gen_callee_3403e7_002579ec(frame.f_30);
  value->f_18 = frame.f_30[0];
  gen_callee_00f46b_00265d68(frame.f_40);
  value->f_8 = 1;
  return;
}
