/* GT PSP EBOOT 0x0005956c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_04_0005956c(GenObj_front_04_arg0_b30ed2 *value, s32 value2)
{
  void *handle;
  handle = 0;
  if ((((((u8) value->f_16) != '\0') && ((-1) < value2)) && (value2 < 2)) && ((*((s8 *) (((void *) (((void *) value) + value2)) + 0x40))) != '\0'))
  {
    handle = ((void *) (((void *) value) + (value2 * 0x30))) + 0x58;
  }
  return handle;
}
