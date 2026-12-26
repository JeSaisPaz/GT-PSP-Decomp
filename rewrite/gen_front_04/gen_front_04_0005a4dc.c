/* GT PSP EBOOT 0x0005a4dc - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005a4dc(GenObj_front_04_arg0_661f7b *object, s32 value2)
{
  GenObj_front_04_0005a4dc_tmp *entry;
  u32 word;
  entry = ((void *) (((void *) GT_LOAD_P(GenObj_front_04_0005a4dc_tmp, object->f_0)) + (value2 * 0x50))) + 0x4120;
  word = 0;
  if ((entry->f_17 != '\0') && ((word = 1, (entry->f_18 != '\0') || (((u8) entry->f_1c) == '\0'))))
  {
    word = 0;
  }
  return word;
}
