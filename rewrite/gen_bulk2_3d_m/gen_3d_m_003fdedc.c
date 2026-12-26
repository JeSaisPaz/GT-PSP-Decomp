/* GT PSP EBOOT 0x003fdedc - leaf helper */
#include "gen_bulk2_3d_m.h"

void gen_3d_m_003fdedc(u8 *object, u8 *object2, u8 *object3)
{
  u8 word;
  word = *object3;
  for (; object2 != object; object = ((void *) object) + 1)
  {
    *object = word;
  }

  return;
}
