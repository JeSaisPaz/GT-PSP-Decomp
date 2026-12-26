/* GT PSP EBOOT 0x002e2ef4 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e2ef4(s32 value, s16 *object2)
{
  s32 offset;
  offset = 0;
  do
  {
    offset = offset + 1;
    if ((*object2) == value)
    {
      FUN_002eb874((s32) (*object2), 3, 0, 0);
      FUN_002eb1a8((s32) (*object2));
      *object2 = -1;
      return;
    }
    object2 = (s16 *) (((u8 *) object2) + 2);
  }
  while (offset < 2);
  return;
}
