/* GT PSP EBOOT 0x003278d0 - leaf helper */
#include "g2m_b12.h"
u32 gen_g2m_b12_003278d0(u32 *object, u32 *object2)
{
  u32 word;
  word = 0xffffffff;
  if ((*object2) <= (*object))
  {
    word = (u32) ((*object2) < (*object));
  }
  return word;
}
