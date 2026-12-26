/* GT PSP EBOOT 0x000293e4 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_morganizer_000293e4(u32 value, u32 value2, u32 value3, GenObj_front02_arg3_b529de *object4)
{
  GenFrame_000293e4 frame;
  void *handle;
  s32 state;
  GenObj_front02_000293e4_ptr *entry;
  (void) value;
  (void) value3;
  entry = GT_LOAD_P(GenObj_front02_000293e4_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004962b4);
  }
  GT_LOAD_FN(GenVfn_000293e4_1, GT_LOAD_P(GenVt_000293e4_ptr, entry->f_0)->f_c)(frame.f_18, entry);
  gen_callee_000257a8(&frame.f_1c, value2);
  if (frame.f_1c == 0)
  {
    gen_callee_00257b7c(gen_str_004962f8);
  }
  handle = gen_callee2_000254d0(frame.f_1c);
  gen_callee_0005b43c(handle, GT_LOAD_P(u8, frame.f_18[0]));
  gen_callee2_002579ec(&frame.f_1c);
  if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
  }
  return;
}
