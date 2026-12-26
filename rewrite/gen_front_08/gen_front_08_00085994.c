/* GT PSP EBOOT 0x00085994 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_00085994(GenObj_front_08_arg0_07eb58 *value)
{
  GenObj_front_08_00085994_tmp *entry;
  s32 word;
  word = 0;
  entry = ((void *) (((void *) value) + (value->f_48 * 0xc))) + 0x10;
  if ((-1) < value->f_48)
  {
    word = (entry->f_10 - entry->f_c) >> 3;
  }
  return word;
}
