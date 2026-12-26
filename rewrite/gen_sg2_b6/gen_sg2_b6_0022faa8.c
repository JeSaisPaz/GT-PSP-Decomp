/* GT PSP EBOOT 0x0022faa8 - leaf helper */
#include "gen_sg2_b6.h"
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

u32 gen_sg2_b6_0022faa8(s32 *object, u32 value2)
{
  GenFrame_0022faa8 frame;
  GenObj_sg2_b6_0022faa8_tmp *entry;
  u32 state;
  u64 result;
  u64 result2;
  result = gen_callee_81477a_00329fb4();
  gen_callee_4c6ed1_0022f604(&frame.f_40, value2);
  if (frame.f_40 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8cec);
  }
  result2 = gen_callee_7566ce_00317668(frame.f_40 + 0x14);
  gen_callee_5725f3_002579ec(&frame.f_40);
  gen_callee_cb18cb_0022f7a8(&frame.f_3c);
  entry = GT_LOAD_P(void, frame.f_3c);
  if (GT_LOAD_P(void, frame.f_3c) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8cec);
  }
  state = ((u32) result2) - ((s32) result);
  frame.f_30 = gen_callee_9c80ff_00317740(state, (((s32) (((u64) result2) >> 0x20)) - ((s32) (((u64) result) >> 0x20))) - ((u32) (((u32) result2) < state)));
  entry->f_14 = frame.f_30;
  frame.f_38 = frame.f_30;
  if (((void *) object) != (&frame.f_3c))
  {
    gen_callee_10fe37_fixd404c4_00257ad8(object, GT_LOAD_P(void, frame.f_3c));
  }
  return gen_callee_5725f3_fixde78b1_002579ec(&frame.f_3c);
}
