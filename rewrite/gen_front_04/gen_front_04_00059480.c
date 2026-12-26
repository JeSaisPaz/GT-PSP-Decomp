/* GT PSP EBOOT 0x00059480 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059480(GenObj_front_04_arg0_78045e *value, void *value2)
{
  if (value2 == 0)
  {
    gen_callee_65709b_00332018(((void *) value) + 4, 0, 0x11);
    return;
  }
  gen_callee_aa5a2e_00378830(((void *) value) + 4, value2, 0x10);
  value->f_13 = 0;
  return;
}
