/* GT PSP EBOOT 0x00372a8c - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00372a8c(s32 *object)
{
  u32 result;
  if ((*object) == 0)
  {
    return;
  }
  result = gen_callee_00372a84(object);
  gen_callee2_00331254(result);
  return;
}
