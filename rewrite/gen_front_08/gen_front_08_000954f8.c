/* GT PSP EBOOT 0x000954f8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000954f8(GenObj_front_08_arg0_75694b *value, u32 value2, void *value3)
{
  GenFrame_000954f8 frame;
  GenObj_front_08_000954f8_ptr *entry;
  if (value->f_c != 0)
  {
    gen_callee_60ed9e_001276b0(frame.f_20, value3);
    entry = gen_callee_657d38_000f4d58(value->f_c_u32, value2);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_000954f8_1, GT_LOAD_P(GenVt_000954f8_ptr, entry->f_0)->f_68)(entry, frame.f_20);
    }
  }
  return;
}
