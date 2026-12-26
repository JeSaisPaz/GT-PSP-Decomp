/* GT PSP EBOOT 0x00076e54 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00076e54(GenObj_front_06_arg0_c4acd0 *object)
{
  GenObj_front_06_00076e54_ptr *entry;
  s32 offset;
  offset = 0x18;
  entry = ((void *) object) + 0x2c;
  object->f_0 = 0;
  object->f_24 = object->f_24 & 0x80000000;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_28 = 0;
  do
  {
    entry->f_0 = 0;
    offset = offset + (-1);
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry->f_c = 0;
    gen_callee_26e077_00396b4c(((void *) entry) + 0x10);
    entry->f_2c = 0;
    entry->f_30 = 0;
    entry->f_34 = 0;
    entry = ((void *) entry) + 0x38;
  }
  while (offset != 0);
  object->f_14 = 0;
  object->f_10 = 0;
  object->f_18 = 0;
  object->f_20 = 0;
  object->f_c = 0;
  object->f_1c = 0;
  object->f_28 = 0;
  return;
}
