/* GT PSP EBOOT 0x000049d4 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_maparray_000049d4(s32 *object)
{
  GenFrame_000049d4 frame;
  void *handle;
  s32 result;
  u32 result2;
  s32 result3;
  s32 result4;
  s32 result5;
  s32 result6;
  s32 result7;
  s32 state;
  gen_callee_00265b3c(frame.f_20, gen_str_0049402c);
  handle = gen_callee_00257c20(0x38, 4);
  gen_callee_0027a914(handle, frame.f_20);
  GT_STORE_P(frame.f_1c , handle);
  gen_callee2_00272ab4(frame.f_18, &frame.f_1c);
  gen_callee_00265d68(frame.f_20);
  result = frame.f_18[0];
  if (frame.f_18[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  result2 = gen_callee_00004518();
  gen_callee_00278ad4(result, gen_str_0049403c, result2);
  result3 = frame.f_18[0];
  if (frame.f_18[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  gen_calleefix1_00382fb0(result3, gen_arru8_00494048, gen_func_00004e60);
  result4 = frame.f_18[0];
  if (frame.f_18[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  gen_calleefix1_00382fb0(result4, gen_str_00494050, gen_func_00005608);
  result5 = frame.f_18[0];
  if (frame.f_18[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  gen_calleefix1_00382fb0(result5, gen_str_00494064, gen_func_000055c0);
  result6 = frame.f_18[0];
  if (frame.f_18[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  gen_calleefix1_00382fb0(result6, gen_str_00494070, gen_func_00005574);
  result7 = frame.f_18[0];
  if (frame.f_18[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  gen_calleefix1_00382fb0(result7, gen_str_0049407c, gen_func_00005528);
  if (frame.f_18[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  gen_calleefix1_00382fb0(frame.f_18[0], gen_str_0049408c, gen_func_000054dc);
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00494034);
  }
  gen_callee_00278e50(state, frame.f_18);
  gen_callee_002579ec(frame.f_18);
  return;
}
