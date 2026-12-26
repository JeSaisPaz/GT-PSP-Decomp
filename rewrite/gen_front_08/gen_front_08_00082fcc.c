/* GT PSP EBOOT 0x00082fcc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00082fcc(GenObj_front_08_arg0_9411ae *value)
{
  u32 word;
  word = 1;
  if (value->f_c == '\0')
  {
    word = 4;
  }
  return word;
}
