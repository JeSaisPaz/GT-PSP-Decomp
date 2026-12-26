/* GT PSP EBOOT 0x003448bc - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_003448bc(s32 *object, u32 value2, u32 value3)
{
  u32 result;
  u32 result2;
  (void) value2;
  if ((*object) == 0)
  {
    return 0;
  }
  result = gen_callee_00344814(object, value2);
  result2 = gen_callee_0034489c(object, result, value3);
  return result2;
}
