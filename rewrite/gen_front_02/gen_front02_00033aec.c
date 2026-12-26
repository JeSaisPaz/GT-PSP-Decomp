/* GT PSP EBOOT 0x00033aec - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_00033aec(u8 *object, s32 value2, GenObj_front02_arg2_817c1f *object3)
{
  GenFrame_00033aec frame;
  u32 result;
  GenObj_front02_00033aec_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_front02_00033aec_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497a2c);
    }
    result = GT_LOAD_FN(GenVfn_00033aec_1, GT_LOAD_P(GenVt_00033aec_ptr, entry->f_0)->f_3c)(entry);
    result = gen_callee_00127918(result);
    gen_callee_00281b1c(frame.f_20, result);
    if (((void *) object) != frame.f_20)
    {
      gen_callee3_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_002579ec(frame.f_20);
  }
  return;
}
