/* GT PSP EBOOT 0x00084280 - leaf helper */
#include "g2x_extra.h"
s32 gen_g2x_extra_00084280(Arg0Object_04994d *value)
{
  LocalView_g2x_extra_00084280_tmp *object_ptr;
  s32 word;
  word = 0;
  object_ptr = (LocalView_g2x_extra_00084280_tmp *) (((u8 *) (((void *) value) + (value->s32_54 * 0xc))) + 0x20);
  if ((-1) < value->s32_54)
  {
    word = (object_ptr->s32_c - object_ptr->s32_8) >> 3;
  }
  return word;
}
