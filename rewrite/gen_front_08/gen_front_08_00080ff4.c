/* GT PSP EBOOT 0x00080ff4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080ff4(u32 value, u32 value2)
{
  s32 state;
  GenObj_front_08_00080ff4_ptr *entry;
  (void) value;
  state = gen_callee_e68c77_000669c0(value2, 5);
  if ((state != 0) && ((entry = gen_callee_5e255f_0006b8d4(state), entry != 0)))
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00080ff4_ptr, entry->f_0);
    while (state = GT_LOAD_FN(GenVfn_00080ff4_1, GT_LOAD_P(GenVt_00080ff4_ptr, entry->f_0)->f_8c)(entry), state == 0)
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00080ff4_ptr, entry->f_0);
    }

  }
  return;
}
