/* GT PSP EBOOT 0x0001bb5c - leaf helper */
#include "g2m_b00.h"
u32 gen_g2m_b00_0001bb5c(Arg0Object_e0aa2e *value, Arg0Object_e0aa2e *value2)
{
  u32 word;
  word = 0;
  if ((value->f32_8 != value2->f32_8) && ((word = 0xffffffff, value2->f32_8 <= value->f32_8)))
  {
    word = 1;
  }
  return word;
}
