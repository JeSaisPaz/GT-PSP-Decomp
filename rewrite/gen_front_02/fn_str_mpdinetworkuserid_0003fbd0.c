/* GT PSP EBOOT 0x0003fbd0 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mpdinetworkuserid_0003fbd0(u32 *object, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0003fbd0 frame;
  u32 result;
  u32 result2;
  s32 state;
  u32 *handle;
  handle = &frame.f_60;
  if (value3 < 1)
  {
    return;
  }
  gen_callee_00229338(&frame.f_50, value4);
  if (frame.f_50 == 0)
  {
    gen_callee_00257b7c(gen_str_0049880c);
  }
  result = gen_callee_002291b8(frame.f_50);
  gen_callee_00305f98(frame.f_4c);
  result2 = gen_callee_0030579c();
  state = gen_callee_00305438(result2, frame.f_4c);
  if (state == 0)
  {
    handle = &frame.f_54;
    gen_callee_00293a6c(handle, 0);
    if (object != handle)
    {
      gen_callee4_00257ad8(object, frame.f_54);
    }
  }
  else
  {
    state = gen_callee_003056dc(result, frame.f_4c);
    if (state == 0)
    {
      gen_callee2_0003f5a8(&frame.f_5c, value2);
      if (frame.f_5c == 0)
      {
        gen_callee_00257b7c(gen_str_004987cc);
      }
      result2 = gen_callee4_0003f404(frame.f_5c);
      gen_callee_000d05d8(result2, result);
      gen_callee2_002579ec(&frame.f_5c);
      gen_callee_00293a6c(&frame.f_60, 1);
      if (object != (&frame.f_60))
      {
        gen_callee4_00257ad8(object, frame.f_60);
      }
    }
    else
    {
      handle = &frame.f_58;
      gen_callee_00293a6c(handle, 0);
      if (object != handle)
      {
        gen_callee4_00257ad8(object, frame.f_58);
      }
    }
  }
  gen_callee_002579ec(handle);
  gen_callee_00305290(frame.f_4c);
  gen_callee2_002579ec(&frame.f_50);
  return;
}
