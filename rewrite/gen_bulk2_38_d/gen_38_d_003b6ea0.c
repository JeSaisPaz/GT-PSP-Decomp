/* GT PSP EBOOT 0x003b6ea0 - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003b6ea0(GenObj_38_d_arg2_5f4a0e *object, s32 value2, GenObj_38_d_arg2_5f4a0e *object3)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u32 word6;
  u32 word7;
  s32 offset;
  if (value2 != 0)
  {
    offset = 0;
    do
    {
      offset = offset + 1;
      if (object != 0)
      {
        word = object3->f_4;
        word2 = object3->f_8;
        word3 = object3->f_c;
        word4 = object3->f_10;
        word5 = object3->f_14;
        word6 = object3->f_18;
        word7 = object3->f_1c;
        object->f_0 = object3->f_0;
        object->f_4 = word;
        object->f_8 = word2;
        object->f_c = word3;
        object->f_10 = word4;
        object->f_14 = word5;
        object->f_18 = word6;
        object->f_1c = word7;
      }
      object = ((void *) object) + 0x20;
    }
    while (value2 != offset);
  }
  return;
}
