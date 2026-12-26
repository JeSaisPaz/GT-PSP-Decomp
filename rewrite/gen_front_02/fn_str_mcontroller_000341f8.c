/* GT PSP EBOOT 0x000341f8 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcontroller_000341f8(u32 value, u32 value2, s32 value3, GenObj_front02_arg3_c9fe80 *value4)
{
  GenFrame_000341f8 frame;
  void *handle;
  GenObj_front02_000341f8_ptr *entry;
  u32 result;
  (void) value;
  if (0 < value3)
  {
    result = 0;
    if (1 < value3)
    {
      entry = GT_LOAD_P(GenObj_front02_000341f8_ptr, value4->f_4);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_00497a2c);
      }
      result = GT_LOAD_FN(GenVfn_000341f8_1, GT_LOAD_P(GenVt_000341f8_ptr, entry->f_0)->f_3c)(entry);
    }
    gen_callee_000338f0(&frame.f_30, value2);
    if (frame.f_30 == 0)
    {
      gen_callee_00257b7c(gen_str_00497ab4);
    }
    handle = gen_callee_00033498(frame.f_30, 0);
    gen_callee2_002579ec(&frame.f_30);
    gen_callee_0027d0f4(frame.f_2c, value4);
    gen_callee_00033db0(handle, frame.f_2c, result);
    gen_callee_002579ec(frame.f_2c);
  }
  return;
}
