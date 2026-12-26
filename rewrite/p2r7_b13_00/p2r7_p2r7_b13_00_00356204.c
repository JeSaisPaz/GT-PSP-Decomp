/* GT PSP EBOOT 0x00356204 - leaf helper */
#include "p2r7_b13_00.h"
u32 p2r7_p2r7_b13_00_00356204(void *value, u32 value2, u32 value3)
{
  s32 state;
  u32 word;
  LocalView_p2r7_b13_00_00356204_tmp3 *object_ptr;
  (void) value2;
  state = FUN_00356018(value, value2);
  object_ptr = (state * 0x10) + value;
  word = 0;
  if (state != 0xff)
  {
    object_ptr->u32_c = value3;
    FUN_00355b7c(value, value + 0x204, 3, state);
    word = object_ptr->u32_8;
  }
  return word;
}
