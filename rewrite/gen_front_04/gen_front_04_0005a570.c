/* GT PSP EBOOT 0x0005a570 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_04_0005a570(GenObj_front_04_arg0_af2510 *object, s32 value2)
{
  GenObj_front_04_0005a570_tmp *entry;
  s32 word;
  entry = ((void *) (((void *) GT_LOAD_P(GenObj_front_04_0005a570_tmp, object->f_0)) + (value2 * 0x50))) + 0x4120;
  word = -1;
  if (entry->f_18 == '\0')
  {
    word = (s32) entry->f_1e;
  }
  return word;
}
