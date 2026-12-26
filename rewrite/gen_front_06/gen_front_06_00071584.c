/* GT PSP EBOOT 0x00071584 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00071584(u32 value, s8 *object2)
{
  u32 result;
  (void) value;
  result = 0;
  if ((*object2) != '\0')
  {
    result = gen_callee_8f4826_0007152c(value, object2);
  }
  return result;
}
