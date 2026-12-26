/* GT PSP EBOOT 0x000a0068 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_000a0068(s32 value, void *object2)
{
  s32 state;
  state = gen_callee_c3534c_000a1f60(gt_ptr_from_u32(value + 8), object2);
  if (state != 0)
  {
    gen_callee_e71382_0009fff0(value);
  }
  return state;
}
