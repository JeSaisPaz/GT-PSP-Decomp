/* GT PSP EBOOT 0x002d4754 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_2c_retry_002d4754(s8 *object, s8 *object2)
{
  do
  {
    object = gen_callee_d99ee4_002d45f0(object, object2, gen_arru8_0048c89c, gen_arru8_0048c8a0);
    if ((*object) == '\0')
    {
      return object;
    }
  }
  while ((*object2) == '\0');
  return object;
}
