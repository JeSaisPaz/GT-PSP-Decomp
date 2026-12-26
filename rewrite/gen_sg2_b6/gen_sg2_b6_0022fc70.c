/* GT PSP EBOOT 0x0022fc70 - leaf helper */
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

u32 gen_sg2_b6_0022fc70(u8 *object)
{
  GenFrame_0022fc70 frame;
  GenObj_sg2_b6_0022fc70_tmp *entry;
  u64 result;
  result = gen_callee_c7de8e_00329ee4();
  frame.f_2c = gen_callee_9c80ff_00317740((s32) result, (s32) (((u64) result) >> 0x20));
  frame.f_20 = frame.f_2c;
  gen_callee_cb18cb_0022f7a8(&frame.f_30);
  entry = GT_LOAD_P(void, frame.f_30);
  if (GT_LOAD_P(void, frame.f_30) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8cec);
  }
  entry->f_14 = frame.f_2c;
  if (((void *) ((void *) object)) != (&frame.f_30))
  {
    gen_callee_a4acde_fixedf128_00257ad8(object, GT_LOAD_P(void, frame.f_30));
  }
  return gen_callee_5725f3_fixde78b1_002579ec(&frame.f_30);
}
