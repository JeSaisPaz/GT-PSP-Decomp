/* GT PSP EBOOT 0x00062830 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 *gen_front_06_00062830(GenObj_front_06_arg0_b71f49 *object, GenObj_front_06_arg1_4776e2 *object2)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  object2->f_0 = object->f_0;
  object2->f_4 = object->f_4;
  object2->f_8 = object->f_8;
  object2->f_9 = object->f_9;
  object2->f_a = object->f_a;
  object2->f_b = object->f_b;
  word = object->f_14;
  object2->f_c = object->f_10;
  object2->f_10 = word;
  object2->f_14 = object->f_18;
  word4 = object->f_26;
  word3 = object->f_2a;
  word2 = object->f_2e;
  object2->f_18 = object->f_22;
  object2->f_1c = word4;
  object2->f_20 = word3;
  object2->f_24 = word2;
  object2->f_28 = object->f_1c;
  object2->f_2c = object->f_20;
  object2->f_2d = object->f_21;
  return ((void *) object2) + 0x30;
}
