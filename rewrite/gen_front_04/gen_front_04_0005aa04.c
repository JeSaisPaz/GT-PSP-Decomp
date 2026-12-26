/* GT PSP EBOOT 0x0005aa04 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005aa04(GenObj_front_04_arg0_1c9d90 *object, s32 value2, u32 value3_word)
{
  u16 value3 = (u16) value3_word;
  GenObj_front_04_0005aa04_tmp *entry;
  entry = ((void *) GT_LOAD_P(GenObj_front_04_0005aa04_tmp, object->f_0)) + (value2 * 2);
  if (entry->f_3e84 == (-1))
  {
    entry->f_3e84_u16 = value3;
  }
  return;
}
