/* GT PSP EBOOT 0x00092204 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00092204(GenObj_front_08_arg0_c94115 *value)
{
  u32 word;
  word = 1;
  if ((value->f_a8 == '\0') || (value->f_a9 != '\0'))
  {
    word = 0;
  }
  return word;
}
