/* GT PSP EBOOT 0x001233d8 - leaf helper */
#include "b04_course_03.h"
u8 *gen_b04_course_03_001233d8(Arg0Object_6de345 *value)
{
  s32 word;
  u8 *aux_ptr;
  aux_ptr = ((void *) value) + 0x1fd4;
  if (value->u8_204c != '\0')
  {
    aux_ptr = ((void *) value) + 0x2010;
  }
  return aux_ptr;
}
