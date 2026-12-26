/* GT PSP EBOOT 0x000342dc - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front02_000342dc(u32 value, GenObj_front02_arg1_81e8a4 *object2)
{
  GenFrame_000342dc frame;
  void *handle;
  GenFp_000342dc_ptr word;
  GenObj_front02_000342dc_ptr2 *entry;
  handle = gen_callee_00033498(value, 0);
  entry = GT_LOAD_P(GenObj_front02_000342dc_ptr2, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00497a2c);
  }
  word = GT_LOAD_FN(GenFp_000342dc_ptr, GT_LOAD_P(GenVt_000342dc_ptr2, entry->f_0)->f_9c);
  gen_callee_00281b1c(frame.f_30, 0);
  (*word)(frame.f_2c, entry, frame.f_30);
  gen_callee_002579ec(frame.f_30);
  gen_callee_00033db0(handle, frame.f_2c, 0);
  return gen_callee_002579ec(frame.f_2c);
}
