/* GT PSP EBOOT 0x0022411c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022411c(u8 *object)
{
  GenFrame_0022411c frame;
  void *handle;
  s32 state;
  u64 result;
  u32 lo;
  u32 hi;
  hi = 0;
  handle = gen_callee_aa9ee2_002b9974();
  state = gen_callee_83afe4_00331fd8(handle, gen_arru8_004a7898);
  lo = 0x4694a0;
  if (state != 0)
  {
    handle = gen_callee_aa9ee2_002b9974();
    state = gen_callee_432b19_00331fd8(handle, gen_tbl_004a789c);
    lo = 0x4694b7;
    if (state != 0)
    {
      handle = gen_callee_aa9ee2_002b9974();
      state = gen_callee_83afe4_00331fd8(handle, gen_arru8_004a78a0);
      lo = 0x4694a5;
      if (state != 0)
      {
        result = gen_callee_819ee2_002b9724();
        result = gen_callee_747a25_0036c2b4((u32) result, (u32) (result >> 0x20), 0x3b, 0);
        lo = (u32) result;
        hi = (u32) (result >> 0x20);
      }
    }
  }
  gen_callee_e90c9d_00259ee8(frame.f_20, 0, lo, hi);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
