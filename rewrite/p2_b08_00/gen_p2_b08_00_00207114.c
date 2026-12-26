/* GT PSP EBOOT 0x00207114 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_00207114(Arg0Object_dcc0bc *object, Arg0Object_dcc0bc *object2)
{
  u32 word;
  word = 0;
  if (((object->f32_0 == object2->f32_0) && (object->f32_4 == object2->f32_4)) && ((word = 1, (object->f32_8 != object2->f32_8) || (object->f32_c != object2->f32_c))))
  {
    word = 0;
  }
  return word;
}
