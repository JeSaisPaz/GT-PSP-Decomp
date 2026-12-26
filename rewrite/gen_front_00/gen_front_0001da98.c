/* GT PSP EBOOT 0x0001da98 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001da98(void *value, s8 *object2)
{
  GenFrame_0001da98 frame;
  if ((*object2) != '\0')
  {
    gen_callee_00316eac(frame.f_110, object2, 0x80);
    gen_callee_0001d9f8(value, frame.f_110);
  }
  return;
}
