/* GT PSP EBOOT 0x00345814 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00345814(u32 *object, u32 value2)
{
  u32 state;
  state = gen_callee_003457a0(value2);
  if (state < 0xe)
  {
    *object = state;
  }
  return (u8) (state < 0xe);
}
