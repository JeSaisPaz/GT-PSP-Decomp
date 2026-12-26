/* GT PSP EBOOT 0x00086878 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_08_arg0_70ca31 *gen_front_08_00086878(GenObj_front_08_arg0_70ca31 *object, GenObj_front_08_arg1_7bf26d *object2)
{
  u8 word;
  u8 word2;
  u8 word3;
  u16 word4;
  u32 word5;
  u32 word6;
  u32 word7;
  u32 word8;
  GenObj_front_08_00086878_ptr *entry;
  s32 offset;
  u32 word9;
  u32 word10;
  word5 = object2->f_4;
  word6 = object2->f_8;
  word7 = object2->f_c;
  object->f_0 = object2->f_0;
  offset = 0;
  object->f_4 = word5;
  object->f_8 = word6;
  object->f_c = word7;
  word5 = object2->f_20;
  word9 = object2->f_24;
  word10 = object2->f_18;
  word8 = object2->f_1c;
  word = object2->f_11;
  word4 = object2->f_14;
  word2 = object2->f_13;
  word3 = object2->f_12;
  object->f_10 = object2->f_10;
  object->f_11 = word;
  object->f_20 = word5;
  object->f_24 = word9;
  object->f_14 = word4;
  object->f_13 = word2;
  object->f_12 = word3;
  object->f_18 = word10;
  object->f_1c = word8;
  entry = (void *) object;
  do
  {
    word5 = object2->f_68;
    offset = offset + 1;
    entry->f_28 = object2->f_28;
    object2 = (void *) (&object2->f_4);
    entry->f_68 = word5;
    entry = ((void *) entry) + 4;
  }
  while (offset != 0x10);
  return object;
}
