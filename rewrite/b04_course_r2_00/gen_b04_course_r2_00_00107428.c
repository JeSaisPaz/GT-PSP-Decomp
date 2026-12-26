/* GT PSP EBOOT 0x00107428 - leaf helper */
#include "b04_course_r2_00.h"
void *gen_b04_course_r2_00_00107428(Arg0Object_3d0834 *value, s32 value2)
{
  void *aux_ptr;
  aux_ptr = 0;
  if (value2 < value->s32_5c)
  {
    aux_ptr = ((u8 *) (((void *) value) + (value2 * 0xc))) + 0x44;
  }
  return aux_ptr;
}
