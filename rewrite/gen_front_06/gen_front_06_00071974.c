/* GT PSP EBOOT 0x00071974 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00071974(u32 *object)
{
  s32 state;
  u32 word;
  state = gen_callee_001723_00067aec(*object);
  word = 1;
  if (state == 0)
  {
    state = gen_callee_72e781_00067120(gt_ptr_from_u32(*object));
    word = 0;
    if (state != 0)
    {
      word = 1;
    }
  }
  return word;
}
