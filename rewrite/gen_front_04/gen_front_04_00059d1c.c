/* GT PSP EBOOT 0x00059d1c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059d1c(GenObj_front_04_arg0_77e3cc *value, void *object2)
{
  (void) object2;
  gen_callee_8a99bb_000a2c18(((void *) value) + 0x120, object2);
  if (((u8) value->f_16) == '\0')
  {
    gen_callee_5e9de0_000a2c18(((void *) value) + 0x50, ((void *) value) + 0x120);
    value->f_16_u8 = 1;
  }
  return;
}
