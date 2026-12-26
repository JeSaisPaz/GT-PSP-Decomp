/* GT PSP EBOOT 0x00062654 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00062654(s32 value, void *value2)
{
  gen_callee_017216_00332018(value + 0x22, 0, 0x11);
  if (value2 == 0)
  {
    return;
  }
  gen_callee_f64f54_00378830(value + 0x22, value2, 0x10);
  return;
}
