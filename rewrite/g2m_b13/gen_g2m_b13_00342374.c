/* GT PSP EBOOT 0x00342374 - leaf helper */
#include "g2m_b13.h"
s32 gen_g2m_b13_00342374(u32 value, u32 value2)
{
  s32 state;
  (void) value;
  state = sceNetAdhocPtpConnect_00476e68(value2, 0, 1);
  if (state == (-0x7fbef8f7))
  {
    state = 0;
  }
  else
    if (state == 0)
  {
    state = 1;
  }
  else
    if ((-1) < state)
  {
    state = -1;
  }
  return state;
}
