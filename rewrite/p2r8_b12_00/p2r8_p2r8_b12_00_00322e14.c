/* GT PSP EBOOT 0x00322e14 - leaf helper */
#include "p2r8_b12_00.h"
u32 p2r8_p2r8_b12_00_00322e14(void *value, s32 value2, u32 value3)
{
  u32 state;
  LocalView_p2r8_b12_00_00322e14_tmp2 *object_ptr;
  object_ptr = (value2 * 0x10) + value;
  object_ptr->s16_e = (s16) value3;
  state = value3;
  if ((-1) < object_ptr->s16_8)
  {
    state = p2r8_p2r8_b12_00_00322e14(value, (s32) object_ptr->s16_8, value3 + 1);
  }
  if ((-1) < object_ptr->s16_a)
  {
    value3 = p2r8_p2r8_b12_00_00322e14(value, (s32) object_ptr->s16_a, value3 + 1);
  }
  if (state < value3)
  {
    state = value3;
  }
  return state;
}
