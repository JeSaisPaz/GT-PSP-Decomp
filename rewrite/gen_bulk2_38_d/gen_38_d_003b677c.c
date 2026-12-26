/* GT PSP EBOOT 0x003b677c - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b677c(GenObj_38_d_arg2_5f4a0e *object, u32 *object2, GenObj_38_d_arg2_5f4a0e *object3)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  u32 word7;
  if (((void *) object2) != object)
  {
    do
    {
      word2 = object3->f_4;
      word3 = object3->f_8;
      word4 = object3->f_c;
      word5 = object3->f_10;
      word6 = object3->f_14;
      word7 = object3->f_18;
      word = object3->f_1c;
      object->f_0 = object3->f_0;
      object->f_1c = word;
      object->f_4 = word2;
      object->f_8 = word3;
      object->f_c = word4;
      object->f_10 = word5;
      object->f_14 = word6;
      object->f_18 = word7;
      object = ((void *) object) + 0x20;
    }
    while (((void *) object2) != object);
  }
  return;
}
