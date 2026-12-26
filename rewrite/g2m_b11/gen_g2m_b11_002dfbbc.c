/* GT PSP EBOOT 0x002dfbbc - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002dfbbc(Arg0Object_8c1e43 *value, Arg1Object_9266ff *value2)
{
  u32 state;
  u32 status;
  status = value->u32_c;
  if (value2->s32_4 == 0)
  {
    state = status & 0xfffffdff;
  }
  else
  {
    state = status | 0x200;
  }
  if (status != state)
  {
    value->u32_c = state;
  }
  return;
}
