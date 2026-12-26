/* GT PSP EBOOT 0x000760d8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000760d8(u32 *object, u32 value2)
{
  GenFrame_000760d8 frame;
  void *handle;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  s32 state;
  u32 *handle7;
  u32 result;
  u32 result2;
  u32 result3;
  gen_callee_8f6f21_002b45f0(frame.f_48, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_48);
  handle2 = gen_callee_638d9f_002b456c(frame.f_48);
  handle3 = gen_callee_638d9f_002b456c(frame.f_48);
  result2 = gen_callee_b9cf80_000715b4(object, handle3);
  handle4 = gen_callee_638d9f_002b456c(frame.f_48);
  result3 = gen_callee_5d41fa_00071584(object, handle4);
  handle5 = gen_callee_638d9f_002b456c(frame.f_48);
  if (frame.f_40 < 1)
  {
    handle7 = (void *) (GT_LOAD_P(u8, frame.f_48[0]) + (-0xc));
    if (handle7 == gen_arru32_00571298)
    {
      return;
    }
  }
  else
  {
    result = *object;
    handle6 = gen_callee_0c0786_0035e344(0x7c);
    gen_callee_f2694d_0007bfbc(handle6, handle2, result);
    gen_callee_d513dc_00071418(object, handle6, result2, result3, handle5);
    gen_callee_b79965_00068798(&frame.f_4c, *object, handle);
    gen_callee_08485b_0007b870(handle6, GT_LOAD_P(u8, frame.f_4c));
    gen_callee_410f69_00066dec(handle6, 1);
    gen_callee_750b75_000672e8(*object, handle6);
    if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_4c) + (-0xc), frame.f_4f);
    }
    handle7 = (void *) (GT_LOAD_P(u8, frame.f_48[0]) + (-0xc));
    if (handle7 == gen_arru32_00571298)
    {
      return;
    }
  }
  state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_48[0]) + (-4), 0xffffffff);
  if (state < 1)
  {
    gen_callee_42d816_0038f554(handle7, &frame.f_50);
  }
  return;
}
