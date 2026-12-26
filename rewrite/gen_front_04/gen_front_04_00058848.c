/* GT PSP EBOOT 0x00058848 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00058848(GenObj_front_04_arg0_a558d8 *object, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  GenObj_front_04_00058848_tmp2 *entry;
  (void) value2;
  state = GT_LOAD_P(GenObj_front_04_00058848_tmp2, object->f_0)->f_30;
  entry = ((void *) GT_LOAD_P(GenObj_front_04_00058848_tmp2, object->f_0)) + (state * 8);
  if (state < 8)
  {
    entry->f_38 = value3;
    entry->f_3c = value4;
    GT_LOAD_P(GenObj_front_04_00058848_tmp2, object->f_0)->f_30 = GT_LOAD_P(GenObj_front_04_00058848_tmp2, object->f_0)->f_30 + 1;
  }
  return (u8) (state < 8);
}
