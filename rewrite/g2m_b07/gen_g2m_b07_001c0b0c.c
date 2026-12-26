/* GT PSP EBOOT 0x001c0b0c - leaf helper */
#include "g2m_b07.h"
void gen_g2m_b07_001c0b0c(Arg0Object_e5df1c *value)
{
  s32 state;
  state = value->s32_25c + (-1);
  if (state < 0)
  {
    state = 0;
  }
  value->s32_25c = state;
  return;
}
