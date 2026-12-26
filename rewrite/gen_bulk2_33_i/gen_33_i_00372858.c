/* GT PSP EBOOT 0x00372858 - leaf helper */
#include "gen_bulk2_33_i.h"

void gen_33_i_00372858(s32 *object)
{
  u32 result;
  if ((*object) == 0)
  {
    return;
  }
  result = gen_callee_00331da0(0x18);
  gen_callee_0037284c(object, result);
  return;
}
