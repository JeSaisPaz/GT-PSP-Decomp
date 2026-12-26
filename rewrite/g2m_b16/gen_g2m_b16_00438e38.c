/* GT PSP EBOOT 0x00438e38 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00438e38(Arg0Object_fe04f2 *value, s32 value2)
{
  u32 state;
  if ((value2 < 0) || ((state = ((value->s32_4 + 0xfU) & 0xfffffff0) + (value2 * ((value->s32_c + 0xfU) & 0xfffffff0)), ((u32) (value->s32_4 + value->s32_8)) <= state)))
  {
    state = 0;
  }
  return state;
}
