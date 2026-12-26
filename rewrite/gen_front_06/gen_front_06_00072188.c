/* GT PSP EBOOT 0x00072188 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00072188(u32 *object, u32 value2, u32 value3_word, u32 value4)
{
  u8 value3 = (u8) value3_word;
  GenFrame_00072188 frame;
  void *handle;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  (void) value2;
  frame.f_40 = value4 & 0xff;
  gen_callee_8f6f21_002b45f0(frame.f_5c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_5c);
  handle2 = gen_callee_638d9f_002b456c(frame.f_5c);
  handle3 = gen_callee_638d9f_002b456c(frame.f_5c);
  result2 = gen_callee_b9cf80_000715b4(object, handle3);
  handle4 = gen_callee_638d9f_002b456c(frame.f_5c);
  result3 = gen_callee_5d41fa_00071584(object, handle4);
  handle5 = gen_callee_638d9f_002b456c(frame.f_5c);
  if (0 < frame.f_54)
  {
    result = *object;
    handle6 = gen_callee_0c0786_0035e344(0x7c);
    gen_callee_466f68_0007b4fc(handle6, handle2, result);
    gen_callee_d513dc_00071418(object, handle6, result2, result3, handle5);
    gen_callee_ca9866_0007ae40(handle6, handle, value3, frame.f_40);
    gen_callee_410f69_00066dec(handle6, 1);
    gen_callee_750b75_000672e8(*object, handle6);
  }
  if (((GT_LOAD_P(u8, frame.f_5c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_5c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_5c[0]) + (-0xc), frame.f_60);
  }
  return;
}
