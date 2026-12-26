/* GT PSP EBOOT 0x00175154 - leaf helper */
#include "g2m_b05.h"
void gen_g2m_b05_00175154(u32 *object, u32 *object2, s32 value3)
{
  if ((value3 == 0) && (object != object2))
  {
    FUN_00257ad8(object, *object2);
    return;
  }
  return;
}
