/* GT PSP EBOOT 0x00448a10 - leaf helper */
#include "g2m_b17.h"
u32 gen_g2m_b17_00448a10(Arg0Object_fe04f2 *value, s32 value2)
{
  u32 state;
  if ((value2 < 0) || ((state = ((value->s32_4 + 0x1fU) & 0xffffffe0) + (value2 * ((value->s32_c + 0x1fU) & 0xffffffe0)), ((u32) (value->s32_4 + value->s32_8)) <= state)))
  {
    state = 0;
  }
  return state;
}
