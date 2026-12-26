/* GT PSP EBOOT 0x002d47b4 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_2c_retry_002d47b4(s8 *object)
{
  GenFrame_002d47b4 frame;
  s32 offset;
  offset = 0;
  while (1)
  {
    while (object = gen_callee_134b41_002d4754(object, frame.f_410), (*object) != '\0')
    {
      offset = offset + 1;
    }

    if (frame.f_410[0] == '\0')
      break;
    offset = offset + 1;
  }

  return offset;
}
